#include "FiveStageExecution.hpp"

#include "FiveStageDecode.hpp"

#include <string>

void IF(PipelineState& state, InsMem& imem) {
    const std::string instruction = imem.readInstr(state.IF.PC);
    if (instruction == std::string(32, '1')) {
        state.IF.nop = true;
        state.ID.nop = true;
    } else {
        state.ID.Instr = instruction;
        state.IF.PC += 4;
    }
}

void ID(PipelineState& state, RegisterFile& registerFile) {
    state.ID.is_hazard = false;
    FS_decode(state, registerFile);
}

void EX(PipelineState& state) {
    state.MEM.wrt_enable = state.EX.wrt_enable;
    state.MEM.Wrt_reg_addr = state.EX.Wrt_reg_addr;
    state.MEM.rd_mem = state.EX.rd_mem;
    state.MEM.wrt_mem = state.EX.wrt_mem;
    state.MEM.Rs = state.EX.Rs;
    state.MEM.Rt = state.EX.Rt;

    if (state.EX.alu_op == "add") {
        state.MEM.ALUresult = state.EX.Read_data1 + state.EX.Read_data2;
    }

    if (state.EX.alu_op == "sub") {
        state.MEM.ALUresult = state.EX.Read_data1 - state.EX.Read_data2;
    }

    if (state.EX.alu_op == "xor") {
        state.MEM.ALUresult = state.EX.Read_data1 ^ state.EX.Read_data2;
    }

    if (state.EX.alu_op == "or") {
        state.MEM.ALUresult = state.EX.Read_data1 | state.EX.Read_data2;
    }

    if (state.EX.alu_op == "and") {
        state.MEM.ALUresult = state.EX.Read_data1 & state.EX.Read_data2;
    }

    if (state.EX.alu_op == "addi") {
        state.MEM.ALUresult = state.EX.Read_data1 + std::stoi(state.EX.Imm);
    }

    if (state.EX.alu_op == "xori") {
        state.MEM.ALUresult = state.EX.Read_data1 ^ std::stoi(state.EX.Imm);
    }

    if (state.EX.alu_op == "ori") {
        state.MEM.ALUresult = state.EX.Read_data1 | std::stoi(state.EX.Imm);
    }

    if (state.EX.alu_op == "andi") {
        state.MEM.ALUresult = state.EX.Read_data1 & std::stoi(state.EX.Imm);
    }

    if (state.EX.alu_op == "lw") {
        state.MEM.ALUresult = state.EX.Read_data1 + std::stoi(state.EX.Imm);
    }

    if (state.EX.alu_op == "sw") {
        state.MEM.ALUresult = state.EX.Read_data1 + std::stoi(state.EX.Imm);
        state.MEM.Store_data = state.EX.Read_data2;
    }

    if (state.EX.alu_op == "jal") {
        state.MEM.Wrt_reg_addr = state.EX.Wrt_reg_addr;
        state.MEM.ALUresult = state.EX.Read_data1 + state.EX.Read_data2;
    }
}

void Mem(PipelineState& state, DataMem& dataMem) {
    state.WB.Rs = state.MEM.Rs;
    state.WB.Rt = state.MEM.Rt;
    state.WB.Wrt_reg_addr = state.MEM.Wrt_reg_addr;
    state.WB.wrt_enable = state.MEM.wrt_enable;

    if (state.MEM.wrt_mem == 1) {
        dataMem.writeDataMem(state.MEM.ALUresult, state.MEM.Store_data);
    } else if (state.MEM.rd_mem == 1) {
        state.WB.Wrt_data = dataMem.readDataMem(state.MEM.ALUresult);
    } else if ((state.MEM.wrt_mem == 0) & (state.MEM.rd_mem == 0)) {
        state.WB.Wrt_data = state.MEM.ALUresult;
    }
}

void WB(PipelineState& state, RegisterFile& registerFile) {
    if (state.WB.wrt_enable == 1) {
        registerFile.writeRF(state.WB.Wrt_reg_addr, state.WB.Wrt_data);
    }
}
