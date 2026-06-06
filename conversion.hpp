#pragma once

#include "types.hpp"
#include <string>

std::string decimalToBinary(int n, int n_bits = 32);
int binaryToDecimal(const std::string& n);
int twosCompliment(const std::string& n);
void reset(PipelineState& state);
int detectHazard(PipelineState& state, int rs);

// Python-style negative indexing slice on a string (end omitted = through end)
std::string pySlice(const std::string& s, int start, int end = -1);
