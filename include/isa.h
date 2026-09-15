#pragma once

#include <unordered_map>
#include <cstdint>
#include <functional>
#include "cpu.h"

namespace nes{
typedef std::function<void(cpu*)> instruction;

extern std::unordered_map<uint8_t, instruction> functionTable;

}