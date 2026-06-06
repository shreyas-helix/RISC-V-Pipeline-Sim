#include "SingleStageDecode.hpp"

#include "conversion.hpp"

DecodedInst decode(const std::string& instruction) {
    DecodedInst decodedInst;
    std::string rs1;
    std::string rs2;
    std::string rd;
    std::string imm;

    if (pySlice(instruction, -7) == "0110011") {
        rs1 = pySlice(instruction, -20, -15);
        rs2 = pySlice(instruction, -25, -20);
        rd = pySlice(instruction, -12, -7);

        if (pySlice(instruction, -15, -12) == "000" && pySlice(instruction, -32, -25) == "0000000") {
            decodedInst.type = "add";
        } else if (pySlice(instruction, -15, -12) == "000" &&
                   pySlice(instruction, -32, -25) == "0100000") {
            decodedInst.type = "sub";
        } else if (pySlice(instruction, -15, -12) == "100" &&
                   pySlice(instruction, -32, -25) == "0000000") {
            decodedInst.type = "xor";
        } else if (pySlice(instruction, -15, -12) == "110" &&
                   pySlice(instruction, -32, -25) == "0000000") {
            decodedInst.type = "or";
        } else if (pySlice(instruction, -15, -12) == "111" &&
                   pySlice(instruction, -32, -25) == "0000000") {
            decodedInst.type = "and";
        }
    } else if (pySlice(instruction, -7) == "0010011") {
        rs1 = pySlice(instruction, -20, -15);
        imm = pySlice(instruction, -32, -20);
        rd = pySlice(instruction, -12, -7);

        if (pySlice(instruction, -15, -12) == "000") {
            decodedInst.type = "addi";
        } else if (pySlice(instruction, -15, -12) == "100") {
            decodedInst.type = "xori";
        } else if (pySlice(instruction, -15, -12) == "110") {
            decodedInst.type = "ori";
        } else if (pySlice(instruction, -15, -12) == "111") {
            decodedInst.type = "andi";
        }
    } else if (pySlice(instruction, -7) == "1100011") {
        rs1 = pySlice(instruction, -20, -15);
        imm = std::string(1, instruction[instruction.size() - 32]) +
              std::string(1, instruction[instruction.size() - 8]) +
              pySlice(instruction, -31, -25) + pySlice(instruction, -12, -8) + "0";
        rs2 = pySlice(instruction, -25, -20);

        if (pySlice(instruction, -15, -12) == "000") {
            decodedInst.type = "beq";
        } else if (pySlice(instruction, -15, -12) == "001") {
            decodedInst.type = "bne";
        }
    } else if (pySlice(instruction, -7) == "0000011") {
        rs1 = pySlice(instruction, -20, -15);
        imm = pySlice(instruction, -32, -20);
        rd = pySlice(instruction, -12, -7);
        decodedInst.type = "lw";
    } else if (pySlice(instruction, -7) == "0100011") {
        rs1 = pySlice(instruction, -20, -15);
        imm = pySlice(instruction, -32, -25) + pySlice(instruction, -12, -7);
        rs2 = pySlice(instruction, -25, -20);
        decodedInst.type = "sw";
    } else if (pySlice(instruction, -7) == "1101111") {
        imm = std::string(1, instruction[instruction.size() - 32]) +
              pySlice(instruction, -20, -12) + std::string(1, instruction[instruction.size() - 21]) +
              pySlice(instruction, -31, -21);
        rd = pySlice(instruction, -12, -7);
        decodedInst.type = "jal";
    } else if (pySlice(instruction, -7) == "1111111") {
        decodedInst.type = "HALT";
    }

    decodedInst.rs1 = rs1;
    decodedInst.rs2 = rs2;
    decodedInst.rd = rd;
    decodedInst.imm = imm;

    return decodedInst;
}
