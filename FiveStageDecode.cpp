#include "FiveStageDecode.hpp"

#include "conversion.hpp"

#include <cstdlib>
#include <string>

void FS_decode(PipelineState& state, RegisterFile& registerFile) {
    reset(state);
    const std::string& instruction = state.ID.Instr;

    if (pySlice(instruction, -7) == "0110011") {
        state.EX.Rs = pySlice(instruction, -20, -15);
        state.EX.Rt = pySlice(instruction, -25, -20);
        state.EX.Wrt_reg_addr = binaryToDecimal(pySlice(instruction, -12, -7));

        const int rs1 = binaryToDecimal(state.EX.Rs);
        const int rs2 = binaryToDecimal(state.EX.Rt);

        const int hazard_rs1 = detectHazard(state, rs1);
        const int hazard_rs2 = detectHazard(state, rs2);

        if (hazard_rs1 == 3 || hazard_rs2 == 3) {
            return;
        }

        if (hazard_rs1 == 1) {
            state.EX.Read_data1 = state.MEM.ALUresult;
        } else if (hazard_rs1 == 2) {
            state.EX.Read_data1 = state.WB.Wrt_data;
        } else {
            state.EX.Read_data1 = registerFile.readRF(rs1);
        }

        if (hazard_rs2 == 1) {
            state.EX.Read_data2 = state.MEM.ALUresult;
        } else if (hazard_rs2 == 2) {
            state.EX.Read_data2 = state.WB.Wrt_data;
        } else {
            state.EX.Read_data2 = registerFile.readRF(rs2);
        }

        state.EX.wrt_enable = 1;
        state.EX.is_I_type = false;

        if (pySlice(instruction, -15, -12) == "000" && pySlice(instruction, -32, -25) == "0000000") {
            state.EX.alu_op = "add";
        } else if (pySlice(instruction, -15, -12) == "000" &&
                   pySlice(instruction, -32, -25) == "0100000") {
            state.EX.alu_op = "sub";
        } else if (pySlice(instruction, -15, -12) == "100" &&
                   pySlice(instruction, -32, -25) == "0000000") {
            state.EX.alu_op = "xor";
        } else if (pySlice(instruction, -15, -12) == "110" &&
                   pySlice(instruction, -32, -25) == "0000000") {
            state.EX.alu_op = "or";
        } else if (pySlice(instruction, -15, -12) == "111" &&
                   pySlice(instruction, -32, -25) == "0000000") {
            state.EX.alu_op = "and";
        }
    } else if (pySlice(instruction, -7) == "0010011") {
        state.EX.Rs = pySlice(instruction, -20, -15);
        state.EX.Imm = pySlice(instruction, -32, -20);
        state.EX.Wrt_reg_addr = binaryToDecimal(pySlice(instruction, -12, -7));

        const int rs1 = binaryToDecimal(state.EX.Rs);

        const int hazard_rs1 = detectHazard(state, rs1);

        if (hazard_rs1 == 3) {
            return;
        }

        if (hazard_rs1 == 1) {
            state.EX.Read_data1 = state.MEM.ALUresult;
        } else if (hazard_rs1 == 2) {
            state.EX.Read_data1 = state.WB.Wrt_data;
        } else {
            state.EX.Read_data1 = registerFile.readRF(rs1);
        }

        state.EX.is_I_type = true;
        state.EX.wrt_enable = 1;

        if (pySlice(instruction, -15, -12) == "000") {
            state.EX.alu_op = "addi";
        } else if (pySlice(instruction, -15, -12) == "100") {
            state.EX.alu_op = "xori";
        } else if (pySlice(instruction, -15, -12) == "110") {
            state.EX.alu_op = "ori";
        } else if (pySlice(instruction, -15, -12) == "111") {
            state.EX.alu_op = "andi";
        }
    } else if (pySlice(instruction, -7) == "0000011") {
        state.EX.Rs = pySlice(instruction, -20, -15);
        state.EX.Imm = pySlice(instruction, -32, -20);
        state.EX.Wrt_reg_addr = binaryToDecimal(pySlice(instruction, -12, -7));

        const int rs1 = binaryToDecimal(state.EX.Rs);

        const int hazard_rs1 = detectHazard(state, rs1);

        if (hazard_rs1 == 3) {
            return;
        }

        if (hazard_rs1 == 1) {
            state.EX.Read_data1 = state.MEM.ALUresult;
        } else if (hazard_rs1 == 2) {
            state.EX.Read_data1 = state.WB.Wrt_data;
        } else {
            state.EX.Read_data1 = registerFile.readRF(rs1);
        }

        state.EX.rd_mem = 1;
        state.EX.wrt_enable = 1;
        state.EX.is_I_type = true;
        state.EX.alu_op = "lw";
    } else if (pySlice(instruction, -7) == "0100011") {
        state.EX.Rs = pySlice(instruction, -20, -15);
        state.EX.Imm = pySlice(instruction, -32, -25) + pySlice(instruction, -12, -7);
        state.EX.Rt = pySlice(instruction, -25, -20);

        const int rs1 = binaryToDecimal(state.EX.Rs);
        const int rs2 = binaryToDecimal(state.EX.Rt);

        const int hazard_rs1 = detectHazard(state, rs1);
        const int hazard_rs2 = detectHazard(state, rs2);

        if (hazard_rs1 == 3 || hazard_rs2 == 3) {
            return;
        }

        if (hazard_rs1 == 1) {
            state.EX.Read_data1 = state.MEM.ALUresult;
        } else if (hazard_rs1 == 2) {
            state.EX.Read_data1 = state.WB.Wrt_data;
        } else {
            state.EX.Read_data1 = registerFile.readRF(rs1);
        }

        if (hazard_rs2 == 1) {
            state.EX.Read_data2 = state.MEM.ALUresult;
        } else if (hazard_rs2 == 2) {
            state.EX.Read_data2 = state.WB.Wrt_data;
        } else {
            state.EX.Read_data2 = registerFile.readRF(rs2);
        }

        state.EX.is_I_type = true;
        state.EX.wrt_mem = 1;
        state.EX.alu_op = "sw";
    } else if (pySlice(instruction, -7) == "1100011") {
        state.EX.Rs = pySlice(instruction, -20, -15);
        state.EX.Imm = std::string(1, instruction[instruction.size() - 32]) +
                       std::string(1, instruction[instruction.size() - 8]) +
                       pySlice(instruction, -31, -25) + pySlice(instruction, -12, -8) + "0";
        state.EX.Rt = pySlice(instruction, -25, -20);

        const int rs1 = binaryToDecimal(state.EX.Rs);
        const int rs2 = binaryToDecimal(state.EX.Rt);

        const int hazard_rs1 = detectHazard(state, rs1);
        const int hazard_rs2 = detectHazard(state, rs2);

        if (hazard_rs1 == 3 || hazard_rs2 == 3) {
            return;
        }

        if (hazard_rs1 == 1) {
            state.EX.Read_data1 = state.MEM.ALUresult;
        } else if (hazard_rs1 == 2) {
            state.EX.Read_data1 = state.WB.Wrt_data;
        } else {
            state.EX.Read_data1 = registerFile.readRF(rs1);
        }

        if (hazard_rs2 == 1) {
            state.EX.Read_data2 = state.MEM.ALUresult;
        } else if (hazard_rs2 == 2) {
            state.EX.Read_data2 = state.WB.Wrt_data;
        } else {
            state.EX.Read_data2 = registerFile.readRF(rs2);
        }

        if (pySlice(instruction, -15, -12) == "000") {
            state.EX.alu_op = "beq";
        } else if (pySlice(instruction, -15, -12) == "001") {
            state.EX.alu_op = "bne";
        }

        const int result = std::abs(state.EX.Read_data1 - state.EX.Read_data2);
        if (static_cast<bool>(result) == (state.EX.alu_op == "bne")) {
            state.IF.PC += twosCompliment(state.EX.Imm) - 4;
            state.ID.nop = true;
            state.EX.nop = true;
        } else {
            state.EX.nop = true;
        }
    } else if (pySlice(instruction, -7) == "1101111") {
        state.EX.Imm = std::string(1, instruction[instruction.size() - 32]) +
                       pySlice(instruction, -20, -12) + std::string(1, instruction[instruction.size() - 21]) +
                       pySlice(instruction, -31, -21) + "0";
        state.EX.Wrt_reg_addr = binaryToDecimal(pySlice(instruction, -12, -7));
        state.EX.Read_data1 = state.IF.PC - 4;
        state.EX.Read_data2 = 4;
        state.EX.wrt_enable = 1;
        state.EX.alu_op = "jal";
        state.IF.PC += twosCompliment(state.EX.Imm) - 4;
        state.ID.nop = true;
    } else {
        state.IF.nop = true;
    }

    if (state.EX.is_I_type) {
        state.EX.Imm = std::to_string(twosCompliment(state.EX.Imm));
    }
}
