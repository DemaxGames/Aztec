#pragma once

#include <unordered_map>
#include <cstdint>
#include <functional>
#include "cpu.h"

namespace nes{
typedef std::function<void(cpu*)> instruction;

extern std::array<instruction, 256> functionTable;
extern std::unordered_map<uint8_t, instruction> mapTable;

}