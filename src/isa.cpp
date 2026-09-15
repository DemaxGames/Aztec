#include "isa.h"

#include <iostream>
#include <source_location>

namespace nes{
//void OPCODE_ADDRMODE
//            Imm #Immediate
//            ZP Zero Page
//            ZPX Zero Page, X
//            A Absolute
//            AX Absolute, X
//            AY Absolute, Y
//            IX Indexed Indirect, X
//            IY Indirect Indexed, Y

void ADC_Imm(cpu *pCpu){
    std::cout << "Executing " << std::source_location::current().function_name() << "\n";

    pCpu->ticks = 2;
    uint8_t old_acc = pCpu->accumulator;

    uint8_t value = pCpu->FetchNextByte();

    pCpu->accumulator += value + pCpu->GetFlag(flags::Carry);

    if(pCpu->accumulator == 0) pCpu->SetFlag(flags::Zero, true);
    pCpu->SetFlag(flags::Carry, old_acc > pCpu->accumulator);
}

void ADC_ZP(cpu *pCpu){
    std::cout << "Executing " << std::source_location::current().function_name() << "\n";

    pCpu->ticks = 3;
    uint8_t old_acc = pCpu->accumulator;

    uint8_t address = pCpu->FetchNextByte();

    pCpu->accumulator += (*pCpu->pMem)[address] + pCpu->GetFlag(flags::Carry);

    if(pCpu->accumulator == 0) pCpu->SetFlag(flags::Zero, true);
    pCpu->SetFlag(flags::Carry, old_acc > pCpu->accumulator);
}

void ADC_ZPX(cpu *pCpu){
    std::cout << "Executing " << std::source_location::current().function_name() << "\n";

    pCpu->ticks = 4;
    uint8_t old_acc = pCpu->accumulator;

    uint8_t address = pCpu->FetchNextByte();

    pCpu->accumulator += (*pCpu->pMem)[address + pCpu->x] + pCpu->GetFlag(flags::Carry);

    if(pCpu->accumulator == 0) pCpu->SetFlag(flags::Zero, true);
    pCpu->SetFlag(flags::Carry, old_acc > pCpu->accumulator);
}

void ADC_A(cpu *pCpu){
    std::cout << "Executing " << std::source_location::current().function_name() << "\n";

    pCpu->ticks = 4;
    uint8_t old_acc = pCpu->accumulator;

    uint8_t address = pCpu->FetchNextByte();
    address |= pCpu->FetchNextByte() << 8;
    
    pCpu->accumulator += (*pCpu->pMem)[address] + pCpu->GetFlag(flags::Carry);

    if(pCpu->accumulator == 0) pCpu->SetFlag(flags::Zero, true);
    pCpu->SetFlag(flags::Carry, old_acc > pCpu->accumulator);
}

void ADC_AX(cpu *pCpu){
    std::cout << "Executing " << std::source_location::current().function_name() << "\n";

    pCpu->ticks = 4;
    uint8_t old_acc = pCpu->accumulator;

    uint8_t address = pCpu->FetchNextByte();
    address |= pCpu->FetchNextByte() << 8;
    
    pCpu->accumulator += (*pCpu->pMem)[address + pCpu->x] + pCpu->GetFlag(flags::Carry);

    if(pCpu->accumulator == 0) pCpu->SetFlag(flags::Zero, true);
    pCpu->SetFlag(flags::Carry, old_acc > pCpu->accumulator);
}

void ADC_AY(cpu *pCpu){
    std::cout << "Executing " << std::source_location::current().function_name() << "\n";

    pCpu->ticks = 4;
    uint8_t old_acc = pCpu->accumulator;

    uint8_t address = pCpu->FetchNextByte();
    address |= pCpu->FetchNextByte() << 8;
    
    pCpu->accumulator += (*pCpu->pMem)[address + pCpu->y] + pCpu->GetFlag(flags::Carry);

    if(pCpu->accumulator == 0) pCpu->SetFlag(flags::Zero, true);
    pCpu->SetFlag(flags::Carry, old_acc > pCpu->accumulator);
}

void ADC_IX(cpu *pCpu){
    std::cout << "Executing " << std::source_location::current().function_name() << "\n";

    pCpu->ticks = 4;
    uint8_t old_acc = pCpu->accumulator;
    
    uint16_t pointer = pCpu->FetchNextByte();
    pointer |= pCpu->FetchNextByte() << 8;

    uint16_t address = (*pCpu->pMem)[pointer + pCpu->x];
    address |= (*pCpu->pMem)[pointer + pCpu->x + 1] << 8;

    pCpu->accumulator += (*pCpu->pMem)[address] + pCpu->GetFlag(flags::Carry);

    if(pCpu->accumulator == 0) pCpu->SetFlag(flags::Zero, true);
    pCpu->SetFlag(flags::Carry, old_acc > pCpu->accumulator);
}

void ADC_IY(cpu *pCpu){
    std::cout << "Executing " << std::source_location::current().function_name() << "\n";

    pCpu->ticks = 4;
    uint8_t old_acc = pCpu->accumulator;
    
    uint16_t pointer = pCpu->FetchNextByte();
    pointer |= pCpu->FetchNextByte() << 8;

    uint16_t address = (*pCpu->pMem)[pointer];
    address |= (*pCpu->pMem)[pointer + 1] << 8;

    pCpu->accumulator += (*pCpu->pMem)[address + pCpu->y] + pCpu->GetFlag(flags::Carry);
    
    if(pCpu->accumulator == 0) pCpu->SetFlag(flags::Zero, true);
    pCpu->SetFlag(flags::Carry, old_acc > pCpu->accumulator);
}

std::unordered_map<uint8_t, instruction> functionTable{
    {0x69, ADC_Imm},
    {0x65, ADC_ZP},
    {0x75, ADC_ZPX},
    {0x6D, ADC_A},
    {0x7D, ADC_AX},
    {0x79, ADC_AY},
    {0x61, ADC_IX},
    {0x71, ADC_IY},
};

}