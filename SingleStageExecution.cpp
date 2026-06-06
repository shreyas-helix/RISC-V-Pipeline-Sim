#include "SingleStageExecution.hpp"

#include "conversion.hpp"

#include <cstdlib>

void PerformOperation(const DecodedInst& dInst, RegisterFile& registerFile, DataMem& dataMem,
                    bool takeBranch, PipelineState& state) {
    if (dInst.type == "add") {
        const int rs1 = binaryToDecimal(dInst.rs1);
        const int rs2 = binaryToDecimal(dInst.rs2);
        const int rd = binaryToDecimal(dInst.rd);
        const int data1 = registerFile.readRF(rs1);
        const int data2 = registerFile.readRF(rs2);
        registerFile.writeRF(rd, data1 + data2);
    } else if (dInst.type == "sub") {
        const int rs1 = binaryToDecimal(dInst.rs1);
        const int rs2 = binaryToDecimal(dInst.rs2);
        const int rd = binaryToDecimal(dInst.rd);
        const int data1 = registerFile.readRF(rs1);
        const int data2 = registerFile.readRF(rs2);
        registerFile.writeRF(rd, data1 - data2);
    } else if (dInst.type == "xor") {
        const int rs1 = binaryToDecimal(dInst.rs1);
        const int rs2 = binaryToDecimal(dInst.rs2);
        const int rd = binaryToDecimal(dInst.rd);
        const int data1 = registerFile.readRF(rs1);
        const int data2 = registerFile.readRF(rs2);
        registerFile.writeRF(rd, data1 ^ data2);
    } else if (dInst.type == "or") {
        const int rs1 = binaryToDecimal(dInst.rs1);
        const int rs2 = binaryToDecimal(dInst.rs2);
        const int rd = binaryToDecimal(dInst.rd);
        const int data1 = registerFile.readRF(rs1);
        const int data2 = registerFile.readRF(rs2);
        registerFile.writeRF(rd, data1 | data2);
    } else if (dInst.type == "and") {
        const int rs1 = binaryToDecimal(dInst.rs1);
        const int rs2 = binaryToDecimal(dInst.rs2);
        const int rd = binaryToDecimal(dInst.rd);
        const int data1 = registerFile.readRF(rs1);
        const int data2 = registerFile.readRF(rs2);
        registerFile.writeRF(rd, data1 & data2);
    } else if (dInst.type == "addi") {
        const int rs1 = binaryToDecimal(dInst.rs1);
        const int imm = twosCompliment(dInst.imm);
        const int rd = binaryToDecimal(dInst.rd);
        const int data1 = registerFile.readRF(rs1);
        registerFile.writeRF(rd, data1 + imm);
    } else if (dInst.type == "xori") {
        const int rs1 = binaryToDecimal(dInst.rs1);
        const int imm = twosCompliment(dInst.imm);
        const int rd = binaryToDecimal(dInst.rd);
        const int data1 = registerFile.readRF(rs1);
        registerFile.writeRF(rd, data1 ^ imm);
    } else if (dInst.type == "ori") {
        const int rs1 = binaryToDecimal(dInst.rs1);
        const int imm = twosCompliment(dInst.imm);
        const int rd = binaryToDecimal(dInst.rd);
        const int data1 = registerFile.readRF(rs1);
        registerFile.writeRF(rd, data1 | imm);
    } else if (dInst.type == "andi") {
        const int rs1 = binaryToDecimal(dInst.rs1);
        const int imm = twosCompliment(dInst.imm);
        const int rd = binaryToDecimal(dInst.rd);
        const int data1 = registerFile.readRF(rs1);
        registerFile.writeRF(rd, data1 & imm);
    } else if (dInst.type == "lw") {
        const int rs1 = binaryToDecimal(dInst.rs1);
        const int imm = twosCompliment(dInst.imm);
        const int rd = binaryToDecimal(dInst.rd);
        int address = registerFile.readRF(rs1);
        address += imm;
        const int result = dataMem.readDataMem(address);
        registerFile.writeRF(rd, result);
    } else if (dInst.type == "sw") {
        const int rs1 = binaryToDecimal(dInst.rs1);
        const int imm = twosCompliment(dInst.imm);
        const int rs2 = binaryToDecimal(dInst.rs2);
        const int data = registerFile.readRF(rs2);
        int address = registerFile.readRF(rs1);
        address += imm;
        dataMem.writeDataMem(address, data);
    } else if (dInst.type == "beq") {
        const int rs1 = binaryToDecimal(dInst.rs1);
        const int imm = twosCompliment(dInst.imm);
        const int rs2 = binaryToDecimal(dInst.rs2);
        const int data1 = registerFile.readRF(rs1);
        const int data2 = registerFile.readRF(rs2);
        const int result = std::abs(data1 - data2);
        if (result == 0) {
            takeBranch = true;
            state.IF.PC += imm;
        }
    } else if (dInst.type == "jal") {
        const int imm = twosCompliment(dInst.imm);
        const int rd = binaryToDecimal(dInst.rd);
        registerFile.writeRF(rd, state.IF.PC + 4);
        takeBranch = true;
        state.IF.PC += imm << 1;
    } else if (dInst.type == "bne") {
        const int rs1 = binaryToDecimal(dInst.rs1);
        const int imm = twosCompliment(dInst.imm);
        const int rs2 = binaryToDecimal(dInst.rs2);
        const int data1 = registerFile.readRF(rs1);
        const int data2 = registerFile.readRF(rs2);
        const int result = std::abs(data1 - data2);
        if (result != 0) {
            takeBranch = true;
            state.IF.PC += imm;
        }
    } else if (dInst.type == "HALT") {
        takeBranch = true;
        state.IF.nop = true;
    }

    if (!takeBranch) {
        state.IF.PC += 4;
    }
}
