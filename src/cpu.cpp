#include "CPU.h"
#include "isa.h"
#include <iostream>

namespace nes{

    cpu::cpu(Memory* pMem){
        this->pMem = pMem;
    }

    cpu::~cpu(){

    }


    void cpu::PowerUp(){
        accumulator = 0;
        x = 1;
        y = 0;
        programCounter = 0x0; // TODO: change later to actual logic
        stackPointer = 0xfd;
        SetFlag(flags::Carry, false);
        SetFlag(flags::Zero, false);
        SetFlag(flags::Interrupt_Disable, true);
        SetFlag(flags::Decimal, false);
        SetFlag(flags::Overflow, false);
        SetFlag(flags::Negative, false);
    }

    void cpu::PowerDown(){

    }

    void cpu::Reset(){

    }

    void cpu::Tick(){
        if(ticks != 0){
            ticks--;
            return;
        }
        FetchNextInstruction();
        Execute();
        ticks--;
        return;
    }

    bool cpu::GetFlag(flags flag){
        return flag & flagsRegister;
    }

    void cpu::SetFlag(flags flag, bool value){
        flagsRegister = flagsRegister & (~flag);
        flagsRegister = flagsRegister | (value * flag);
    }

    void cpu::FetchNextInstruction(){
        opcode = FetchNextByte();
    }
    
    uint8_t cpu::FetchNextByte(){
        return (*pMem)[programCounter++];
    }

    void cpu::Execute(){
        if(functionTable.contains(opcode)){
            (functionTable[opcode])(this);
            std::cout << "PC: " << std::hex << programCounter << " AC: " << std::hex << (uint16_t)accumulator << "\n";
        } else {
            std::cout << "Invalid Opcode :" << std::hex << opcode << "\n";
        }
    }


}