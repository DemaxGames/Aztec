#pragma once

#include "AddressSpace.h"
#include <stdint.h>

namespace nes{

enum flags{
    Carry = 0b1,
    Zero = 0b10,
    Interrupt_Disable = 0b100,
    Decimal = 0b1000,
    Overflow = 0b1000000,
    Negative = 0b10000000,
};

class cpu{
public:
    Memory *pMem;

    cpu(Memory* pMem);
    ~cpu();

    void PowerUp();
    void PowerDown();
    void Reset();
    void Tick();
    bool GetFlag(flags flag);
    bool Halted();

    bool power;

    uint8_t accumulator;
    uint8_t stackPointer;
    uint8_t flagsRegister;
    uint16_t programCounter;
    uint8_t x;
    uint8_t y;

    bool halted;
    uint8_t opcode;
    
    size_t ticks;
    void SetFlag(flags flag, bool value);
    void FetchNextInstruction();
    uint8_t FetchNextByte();
    void Execute();
};


}