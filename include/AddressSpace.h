#pragma once

#include <stdint.h>
#include <stddef.h>

namespace nes{

class Memory{
public:
    unsigned char& operator[](size_t addr);
    const unsigned char& operator[](size_t addr) const;

private:
    unsigned char mem[16 * 1024];
};

}