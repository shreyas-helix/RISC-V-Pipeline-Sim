#pragma once

#include "memory.hpp"
#include "types.hpp"

void PerformOperation(const DecodedInst& dInst, RegisterFile& registerFile, DataMem& dataMem,
                    bool takeBranch, PipelineState& state);
