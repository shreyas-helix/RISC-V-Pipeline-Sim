#pragma once

#include "memory.hpp"
#include "types.hpp"

void IF(PipelineState& state, InsMem& imem);
void ID(PipelineState& state, RegisterFile& registerFile);
void EX(PipelineState& state);
void Mem(PipelineState& state, DataMem& dataMem);
void WB(PipelineState& state, RegisterFile& registerFile);
