#pragma once

#include <cstdint>
#include <string>

constexpr int MemSize = 1000;

struct IFState {
    bool nop = false;
    int PC = 0;
};

struct IDState {
    bool nop = true;
    std::string Instr = "0";
    bool is_hazard = false;
};

struct EXState {
    bool nop = true;
    int Read_data1 = 0;
    int Read_data2 = 0;
    std::string Imm = "0";
    std::string Rs = "0";
    std::string Rt = "0";
    int Wrt_reg_addr = 0;
    bool is_I_type = false;
    int rd_mem = 0;
    int wrt_mem = 0;
    std::string alu_op = "0";
    int wrt_enable = 0;
};

struct MEMState {
    bool nop = true;
    int ALUresult = 0;
    int Store_data = 0;
    std::string Rs = "0";
    std::string Rt = "0";
    int Wrt_reg_addr = 0;
    int rd_mem = 0;
    int wrt_mem = 0;
    int wrt_enable = 0;
};

struct WBState {
    bool nop = true;
    int Wrt_data = 0;
    std::string Rs = "0";
    std::string Rt = "0";
    int Wrt_reg_addr = 0;
    int wrt_enable = 0;
};

struct PipelineState {
    IFState IF;
    IDState ID;
    EXState EX;
    MEMState MEM;
    WBState WB;
};

struct DecodedInst {
    std::string type;
    std::string rs1;
    std::string rs2;
    std::string rd;
    std::string imm;
};

class RegisterFile;
class DataMem;
class InsMem;
