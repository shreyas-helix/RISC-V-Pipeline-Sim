#include "FiveStageExecution.hpp"
#include "SingleStageDecode.hpp"
#include "SingleStageExecution.hpp"
#include "memory.hpp"
#include "types.hpp"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

std::string pythonBool(bool value) {
    return value ? "True" : "False";
}

double roundTo(double value, int precision) {
    const double factor = std::pow(10.0, precision);
    return std::round(value * factor) / factor;
}

std::string formatMetric(double value, int precision) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision) << value;
    std::string s = oss.str();
    while (!s.empty() && s.back() == '0') {
        s.pop_back();
    }
    if (!s.empty() && s.back() == '.') {
        s.pop_back();
    }
    return s.empty() ? "0" : s;
}

}  // namespace

class Core {
public:
    Core(const std::string& ioDir, InsMem& imem, DataMem& dmem)
        : myRF(ioDir),
          ioDir_(ioDir),
          ext_imem_(imem),
          ext_dmem_(dmem) {}

    RegisterFile myRF;
    int cycle = 0;
    bool halted = false;
    std::string ioDir_;
    PipelineState state;
    PipelineState nextState;
    InsMem& ext_imem_;
    DataMem& ext_dmem_;
    bool takeBranch = false;
};

class SingleStageCore : public Core {
public:
    SingleStageCore(const std::string& ioDir, InsMem& imem, DataMem& dmem)
        : Core((std::filesystem::path(ioDir) / "SS_").string(), imem, dmem),
          opFilePath_((std::filesystem::path(ioDir) / "StateResult_SS.txt").string()) {}

    void step() {
        if (state.IF.nop) {
            halted = true;
        }

        const std::string instr = ext_imem_.readInstr(state.IF.PC);
        const DecodedInst decodedInst = decode(instr);
        PerformOperation(decodedInst, myRF, ext_dmem_, takeBranch, state);

        myRF.outputRF(cycle);
        printState(state, cycle);
        cycle += 1;
    }

    void printState(const PipelineState& pipelineState, int cycle) {
        std::ofstream wf(opFilePath_, cycle == 0 ? std::ios::trunc : std::ios::app);
        wf << std::string(70, '-') << '\n';
        wf << "State after executing cycle: " << cycle << '\n';
        wf << "IF.PC: " << pipelineState.IF.PC << '\n';
        wf << "IF.nop: " << pythonBool(pipelineState.IF.nop) << '\n';
    }

private:
    std::string opFilePath_;
};

class FiveStageCore : public Core {
public:
    FiveStageCore(const std::string& ioDir, InsMem& imem, DataMem& dmem)
        : Core((std::filesystem::path(ioDir) / "FS_").string(), imem, dmem),
          opFilePath_((std::filesystem::path(ioDir) / "StateResult_FS.txt").string()) {}

    void step() {
        if (state.IF.nop && state.ID.nop && state.EX.nop && state.MEM.nop && state.WB.nop) {
            halted = true;
        }

        if (!state.WB.nop) {
            WB(state, myRF);
            if (state.MEM.nop) {
                state.WB.nop = true;
            }
        } else if (!state.MEM.nop) {
            state.WB.nop = false;
        }

        if (!state.MEM.nop) {
            Mem(state, ext_dmem_);
            if (state.EX.nop) {
                state.MEM.nop = true;
            }
        } else if (!state.EX.nop) {
            state.MEM.nop = false;
        }

        if (!state.EX.nop) {
            EX(state);
            state.MEM.nop = false;
            if (state.ID.nop) {
                state.EX.nop = true;
            }
        } else if (!state.ID.nop) {
            state.EX.nop = false;
        }

        if (!state.ID.nop) {
            state.EX.nop = false;
            ID(state, myRF);
            if (state.IF.nop) {
                state.ID.nop = true;
            }
        } else if (!state.IF.nop) {
            state.ID.nop = false;
        }

        if (!state.IF.nop) {
            if (state.ID.nop || (state.EX.nop && state.ID.is_hazard)) {
                // stall
            } else {
                IF(state, ext_imem_);
                if (!state.IF.nop) {
                    state.ID.nop = false;
                }
            }
        }

        myRF.outputRF(cycle);
        printState(state, cycle);
        cycle += 1;
    }

    void printState(const PipelineState& pipelineState, int cycle) {
        std::ofstream wf(opFilePath_, cycle == 0 ? std::ios::trunc : std::ios::app);
        wf << std::string(70, '-') << '\n';
        wf << "State after executing cycle: " << cycle << '\n';

        wf << "IF.nop: " << pythonBool(pipelineState.IF.nop) << '\n';
        wf << "IF.PC: " << pipelineState.IF.PC << '\n';

        wf << "ID.nop: " << pythonBool(pipelineState.ID.nop) << '\n';
        wf << "ID.Instr: " << pipelineState.ID.Instr << '\n';
        wf << "ID.is_hazard: " << pythonBool(pipelineState.ID.is_hazard) << '\n';

        wf << "EX.nop: " << pythonBool(pipelineState.EX.nop) << '\n';
        wf << "EX.Read_data1: " << pipelineState.EX.Read_data1 << '\n';
        wf << "EX.Read_data2: " << pipelineState.EX.Read_data2 << '\n';
        wf << "EX.Imm: " << pipelineState.EX.Imm << '\n';
        wf << "EX.Rs: " << pipelineState.EX.Rs << '\n';
        wf << "EX.Rt: " << pipelineState.EX.Rt << '\n';
        wf << "EX.Wrt_reg_addr: " << pipelineState.EX.Wrt_reg_addr << '\n';
        wf << "EX.is_I_type: " << pythonBool(pipelineState.EX.is_I_type) << '\n';
        wf << "EX.rd_mem: " << pipelineState.EX.rd_mem << '\n';
        wf << "EX.wrt_mem: " << pipelineState.EX.wrt_mem << '\n';
        wf << "EX.alu_op: " << pipelineState.EX.alu_op << '\n';
        wf << "EX.wrt_enable: " << pipelineState.EX.wrt_enable << '\n';

        wf << "MEM.nop: " << pythonBool(pipelineState.MEM.nop) << '\n';
        wf << "MEM.ALUresult: " << pipelineState.MEM.ALUresult << '\n';
        wf << "MEM.Store_data: " << pipelineState.MEM.Store_data << '\n';
        wf << "MEM.Rs: " << pipelineState.MEM.Rs << '\n';
        wf << "MEM.Rt: " << pipelineState.MEM.Rt << '\n';
        wf << "MEM.Wrt_reg_addr: " << pipelineState.MEM.Wrt_reg_addr << '\n';
        wf << "MEM.rd_mem: " << pipelineState.MEM.rd_mem << '\n';
        wf << "MEM.wrt_mem: " << pipelineState.MEM.wrt_mem << '\n';
        wf << "MEM.wrt_enable: " << pipelineState.MEM.wrt_enable << '\n';

        wf << "WB.nop: " << pythonBool(pipelineState.WB.nop) << '\n';
        wf << "WB.Wrt_data: " << pipelineState.WB.Wrt_data << '\n';
        wf << "WB.Rs: " << pipelineState.WB.Rs << '\n';
        wf << "WB.Rt: " << pipelineState.WB.Rt << '\n';
        wf << "WB.Wrt_reg_addr: " << pipelineState.WB.Wrt_reg_addr << '\n';
        wf << "WB.wrt_enable: " << pipelineState.WB.wrt_enable << '\n';
    }

private:
    std::string opFilePath_;
};

void printPerformanceMetrics(const std::string& ioDir, double cpiSS, double ipcSS, int cyclesSS,
                             double cpiFS, double ipcFS, int cyclesFS, int noOfInstructions) {
    const std::filesystem::path opFilePath =
        std::filesystem::path(ioDir) / "PerformanceMetrics_Result.txt";
    std::ofstream wf(opFilePath);

    wf << "Performance of Single Stage:\n";
    wf << "#Cycles -> " << cyclesSS << '\n';
    wf << "#Instructions -> " << noOfInstructions << '\n';
    wf << "CPI -> " << formatMetric(cpiSS, 5) << '\n';
    wf << "IPC -> " << formatMetric(ipcSS, 6) << "\n\n";

    wf << "Performance of Five Stage:\n";
    wf << "#Cycles -> " << cyclesFS << '\n';
    wf << "#Instructions -> " << noOfInstructions << '\n';
    wf << "CPI -> " << formatMetric(cpiFS, 5) << '\n';
    wf << "IPC -> " << formatMetric(ipcFS, 6) << '\n';
}

int main(int argc, char* argv[]) {
    std::string ioDirArg;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--iodir" && i + 1 < argc) {
            ioDirArg = argv[++i];
        }
    }

    const std::filesystem::path ioDir = std::filesystem::absolute(ioDirArg);

    InsMem imem("Imem", ioDir.string());
    DataMem dmemSS("SS", ioDir.string());
    DataMem dmemFS("FS", ioDir.string());

    SingleStageCore ssCore(ioDir.string(), imem, dmemSS);
    FiveStageCore fsCore(ioDir.string(), imem, dmemFS);

    while (true) {
        if (!ssCore.halted) {
            ssCore.step();
        }
        if (ssCore.halted) {
            break;
        }
    }

    while (true) {
        if (!fsCore.halted) {
            fsCore.step();
        }
        if (fsCore.halted) {
            break;
        }
    }

    dmemSS.outputDataMem();
    dmemFS.outputDataMem();

    const double ipcSS = roundTo(static_cast<double>(ssCore.cycle - 1) / ssCore.cycle, 6);
    const double cpiSS = roundTo(1.0 / ipcSS, 5);
    const double ipcFS = roundTo(static_cast<double>(ssCore.cycle - 1) / fsCore.cycle, 6);
    const double cpiFS = roundTo(1.0 / ipcFS, 5);
    const int noOfInstructions = ssCore.cycle - 1 >= 0 ? ssCore.cycle - 1 : 0;

    printPerformanceMetrics(ioDir.string(), cpiSS, ipcSS, ssCore.cycle, cpiFS, ipcFS, fsCore.cycle,
                            noOfInstructions);

    return 0;
}
