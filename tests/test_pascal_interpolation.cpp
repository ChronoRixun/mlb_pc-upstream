// SPDX-License-Identifier: GPL-2.0-or-later
// Manual centroid interpolation of a fragment input (hand-assembled GCN, no game code or data).
#include <array>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include "shader_recompiler/backend/spirv/emit_spirv.h"
#include "shader_recompiler/frontend/decode.h"
#include "shader_recompiler/frontend/translate/translate.h"
#include "shader_recompiler/ir/ir_emitter.h"
#include "shader_recompiler/ir/passes/ir_passes.h"
#include "shader_recompiler/profile.h"

#ifdef _WIN32
extern "C" void bb_longjmp(void*, int) { std::abort(); }
#endif

int main(int argc, char** argv) {
    using namespace Shader;
    Info info{};
    info.hw_stage = HwStage::Fragment;
    info.sw_stage = SwStage::Fragment;
    RuntimeInfo runtime{};
    runtime.Initialize(HwStage::Fragment, SwStage::Fragment);
    runtime.hw.fs.addr_flags.persp_center_ena = 1;
    runtime.hw.fs.addr_flags.persp_centroid_ena = 1;
    runtime.hw.fs.en_flags = runtime.hw.fs.addr_flags;
    runtime.hw.fs.num_inputs = 1;
    runtime.props.num_allocated_vgprs = 64;
    // Hand-assembled (not taken from any game): attribute 0 components y and z, each
    // interpolated by hand at the centroid as P0 + ci * (P1 - P0) + cj * (P2 - P0).
    // v0/v1 hold the center i/j, v2/v3 the centroid i/j.
    std::vector<u32> code{
        0xc8120102u,              // v_interp_mov_f32 v4, p0, attr0.y
        0xc8160100u,              // v_interp_mov_f32 v5, p10, attr0.y
        0xc81a0101u,              // v_interp_mov_f32 v6, p20, attr0.y
        0xc81e0202u,              // v_interp_mov_f32 v7, p0, attr0.z
        0xc8220200u,              // v_interp_mov_f32 v8, p10, attr0.z
        0xc82a0201u,              // v_interp_mov_f32 v10, p20, attr0.z
        0xd2820014u, 0x04120b02u, // v_mad_f32 v20, v2, v5, v4
        0x3e280706u,              // v_mac_f32 v20, v6, v3
        0xd2820015u, 0x041e0508u, // v_mad_f32 v21, v8, v2, v7
        0x3e2a1503u,              // v_mac_f32 v21, v3, v10
    };
    const std::string mode = argc > 2 ? argv[2] : "pascal";
    if (mode == "no-centroid") runtime.hw.fs.addr_flags.persp_centroid_ena = 0;
    if (mode == "default") runtime.hw.fs.inputs[0].is_default = true;
    std::array<u32, 2> output_regs{20, 21};
    if (mode == "fixture") {
        if (argc < 4) return 2;
        std::ifstream fixture(argv[3], std::ios::binary | std::ios::ate);
        const auto size = fixture.tellg();
        if (size < 12 || size % 4) return 3;
        code.resize((static_cast<size_t>(size) - 8) / 4);
        fixture.seekg(0);
        fixture.read(reinterpret_cast<char*>(output_regs.data()), 8);
        fixture.read(reinterpret_cast<char*>(code.data()), code.size()*4);
        if (!fixture) return 3;
        runtime.hw.fs.num_inputs = 6;
        for (u32 i = 0; i < 6; ++i) runtime.hw.fs.inputs[i].param_index = i;
        info.fs_interpolation[0].primary = Qualifier::Smooth;
    }
    if (mode == "unmatched") code[8] = 0x3e280106u; // v_mac_f32 v20, v6, v0: center i, not centroid j.
    const bool p0_only = mode == "p0" || mode == "p0-center";
    if (mode == "p0-center") {
        code.resize(1);
        code.push_back(0xc8000000u | (30u << 18)); // P1 attr0.x -> v30, center i.
        code.push_back(0xc8010001u | (30u << 18)); // P2 attr0.x -> v30, center j.
    }
    Gcn::GcnCodeSlice slice(code.data(), code.data()+(mode == "p0" ? 1 : code.size()));
    Gcn::GcnDecodeContext decoder;
    std::vector<Gcn::GcnInst> instructions;
    while (!slice.atEnd()) instructions.push_back(decoder.decodeInstruction(slice));
    Common::ObjectPool<IR::Inst> pool;
    IR::Block block(pool);
    Profile profile{}; // Neither per-vertex fragment extension: Pascal.
    profile.supported_spirv = 0x00010600;
    profile.support_int64 = true;
    profile.supports_fragment_shader_barycentric = mode == "khr";
    profile.supports_amd_shader_explicit_vertex_parameter = mode == "amd";
    Gcn::Translator translator(info, runtime, profile);
    translator.Translate(&block, 0, IR::Condition::True, instructions);
    translator.EmitPrologue(&block);
    IR::IREmitter ir(block);
    ir.SetAttribute(IR::Attribute::RenderTarget0,
                    ir.GetVectorReg<IR::F32>(p0_only ? IR::VectorReg::V4 :
                        static_cast<IR::VectorReg>(output_regs[0])), 0);
    if (!p0_only) {
        ir.SetAttribute(IR::Attribute::RenderTarget0,
                        ir.GetVectorReg<IR::F32>(static_cast<IR::VectorReg>(output_regs[1])), 1);
        // Center and centroid components share an input location; do not decorate it Centroid.
        ir.SetAttribute(IR::Attribute::RenderTarget0, ir.GetAttribute(IR::Attribute::Param0, 0), 2);
    }
    ir.SetAttribute(IR::Attribute::RenderTarget0, mode == "escaped"
                        ? ir.GetVectorReg<IR::F32>(IR::VectorReg::V5) : mode == "raw-centroid"
                        ? ir.GetVectorReg<IR::F32>(IR::VectorReg::V2) : ir.Imm32(1.0f), 3);
    ir.Epilogue();
    IR::Program program(info);
    program.blocks.push_back(&block);
    program.post_order_blocks.push_back(&block);
    program.syntax_list.push_back({.data = {.block = &block},
                                   .type = IR::AbstractSyntaxNode::Type::Block});
    program.syntax_list.push_back({.type = IR::AbstractSyntaxNode::Type::Return});
    Optimization::SsaRewritePass(program);
    Optimization::ConstantPropagationPass(program.post_order_blocks);
    Optimization::DeadCodeEliminationPass(program);
    for (auto& inst : block.Instructions()) {
        if (mode == "commuted" && (inst.GetOpcode() == IR::Opcode::FPAdd32 ||
                                   inst.GetOpcode() == IR::Opcode::FPMul32)) {
            const auto a = inst.Arg(0), b = inst.Arg(1);
            inst.SetArg(0, b); inst.SetArg(1, a);
        }
        if (mode == "fma" && inst.GetOpcode() == IR::Opcode::FPAdd32) {
            auto* mul = inst.Arg(0).TryInst();
            if (mul && mul->GetOpcode() == IR::Opcode::FPMul32) {
                IR::IREmitter fused(block, IR::Block::InstructionList::s_iterator_to(inst));
                inst.ReplaceUsesWith(fused.FPFma(IR::F32{mul->Arg(0)}, IR::F32{mul->Arg(1)},
                                                IR::F32{inst.Arg(1)}));
            }
        }
    }
    if (mode != "amd" && mode != "khr") Optimization::LowerManualInterpolation(program, runtime);
    Optimization::ConstantPropagationPass(program.post_order_blocks);
    Optimization::DeadCodeEliminationPass(program);
    Optimization::CollectShaderInfoPass(program, profile);
    u32 centroid = 0;
    for (const auto& inst : block.Instructions()) {
        if (inst.GetOpcode() == IR::Opcode::GetAttribute &&
            IR::IsParam(inst.Arg(0).Attribute())) {
            const auto index = inst.Arg(2).U32();
            if (index == IR::AttributeIndexCentroid) ++centroid;
            if (index >= IR::AttributeIndexDeferredVertex) return 4;
        }
    }
    const bool pascal = mode != "amd" && mode != "khr" && !p0_only;
    if (centroid != (pascal ? 2u : 0u)) return 5;
    if (info.fs_interpolation[0].primary != (p0_only ? (mode == "p0-center" ? Qualifier::Smooth : Qualifier::Flat) :
                                           pascal ? Qualifier::Smooth : Qualifier::PerVertex)) return 6;
    runtime.hw.fs.color_buffers[0].num_format = AmdGpu::NumberFormat::Float;
    Backend::Bindings bindings{};
    const auto spv = Backend::SPIRV::EmitSPIRV(profile, runtime, program, bindings);
    const std::filesystem::path path = argc > 1 ? argv[1] : "pascal-interpolation.spv";
    std::ofstream out(path, std::ios::binary);
    out.write(reinterpret_cast<const char*>(spv.data()), spv.size()*sizeof(u32));
    if (!out) return 7;
    std::printf("PASS %s: %u centroid components, %zu SPIR-V words\n", mode.c_str(), centroid, spv.size());
}
