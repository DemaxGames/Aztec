#include "cpu.h"
#include "isa.h"
#include <iostream>


namespace nes{
    void HLT(cpu *pCpu){
        pCpu->halted = true;
    }

    cpu::cpu(Memory* pMem){
        this->pMem = pMem;
        for(int i = 0; i < functionTable.size(); i++){
            if(mapTable.contains(i)) functionTable[i] = mapTable[i];
            else functionTable[i] = HLT;
        }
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
        halted = false;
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
        if(true){
            (functionTable[opcode])(this);
#ifdef DEBUG
            std::cout << "PC: " << std::hex << programCounter 
            << " AC: " << std::hex << (uint16_t)accumulator 
            << " X: " << std::hex << (uint16_t)x 
            << " Y: " << std::hex << (uint16_t)y
            << "\n";
#endif
        } else {
            std::cout << "Invalid Opcode : 0x" << std::hex << (uint16_t)opcode << "\n";
            halted = true;
        }
    }

    bool cpu::Halted(){
        return halted;
    }
}