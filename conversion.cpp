#include "conversion.hpp"

#include <algorithm>
#include <cmath>
#include <sstream>

std::string pySlice(const std::string& s, int start, int end) {
    const int n = static_cast<int>(s.size());
    if (start < 0) {
        start = n + start;
    }
    if (end < 0) {
        if (end == -1) {
            end = n;
        } else {
            end = n + end;
        }
    }
    if (end < start) {
        return "";
    }
    return s.substr(static_cast<size_t>(start), static_cast<size_t>(end - start));
}

std::string decimalToBinary(int n, int n_bits) {
    const uint32_t mask = (n_bits >= 32) ? 0xFFFFFFFFu : ((1u << n_bits) - 1u);
    uint32_t value = static_cast<uint32_t>(n) & mask;
    std::string binary_n;
    for (int i = n_bits - 1; i >= 0; --i) {
        binary_n.push_back(((value >> i) & 1u) ? '1' : '0');
    }
    return binary_n;
}

int binaryToDecimal(const std::string& n) {
    return static_cast<int>(std::stoul(n, nullptr, 2));
}

int twosCompliment(const std::string& n) {
    if (n.empty()) {
        return 0;
    }
    if (n[0] == '0') {
        return static_cast<int>(std::stoull(n, nullptr, 2));
    }
    const unsigned long long val = std::stoull(n, nullptr, 2);
    const long long neg = -static_cast<long long>(val);
    return static_cast<int>(-(neg & 0x7FFLL));
}

void reset(PipelineState& state) {
    if (state.EX.nop) {
        return;
    }
    state.EX.Read_data1 = 0;
    state.EX.Read_data2 = 0;
    state.EX.Imm = "0";
    state.EX.Rs = "0";
    state.EX.Rt = "0";
    state.EX.Wrt_reg_addr = -1;
    state.EX.is_I_type = false;
    state.EX.rd_mem = 0;
    state.EX.wrt_mem = 0;
    state.EX.alu_op = "0";
    state.EX.wrt_enable = 0;
}

int detectHazard(PipelineState& state, int rs) {
    if (rs == state.MEM.Wrt_reg_addr && state.MEM.rd_mem == 0) {
        return 1;
    }
    if (rs == state.WB.Wrt_reg_addr && state.WB.wrt_enable) {
        return 2;
    }
    if (rs == state.MEM.Wrt_reg_addr && state.MEM.rd_mem != 0) {
        state.EX.nop = true;
        state.ID.is_hazard = true;
        return 3;
    }
    return 0;
}
