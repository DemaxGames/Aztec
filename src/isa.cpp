#include "isa.h"

#include <iostream>
#include <source_location>

#ifdef DEBUG
#define LOG_EXEC() \
    std::cout << "Executing " << std::source_location::current().function_name() << '\n'
#else
#define LOG_EXEC() ((void)0)
#endif


#define CreateFunctionWithAllAddresingMode(FUNCTION, MODE, CYCLES)  \
void FUNCTION##_##MODE(cpu *pCpu){    \
    LOG_EXEC();;   \
    pCpu->ticks = CYCLES;    \
    uint16_t address = MODE(pCpu);    \
    uint16_t value = (*pCpu->pMem)[address];  \
    FUNCTION(pCpu, value);   \
}

#define CreatePointerFunction(FUNCTION, MODE, CYCLES)  \
void FUNCTION##_##MODE(cpu *pCpu){    \
    LOG_EXEC();;   \
    pCpu->ticks = CYCLES;    \
    uint16_t address = MODE(pCpu);    \
    FUNCTION(pCpu, address);   \
} 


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

// Addresing

uint8_t Implied(cpu *pCpu){
    return 0;
}

uint8_t Immediate(cpu *pCpu){
    pCpu->FetchNextByte();
    return pCpu->programCounter - 1;
}

uint8_t ZeroPage(cpu *pCpu){
    uint8_t address = pCpu->FetchNextByte();
    return address;
}

uint8_t ZeroPageX(cpu *pCpu){
    uint8_t address = pCpu->FetchNextByte();
    return address + pCpu->x;
}

uint8_t ZeroPageY(cpu *pCpu){
    uint8_t address = pCpu->FetchNextByte();
    return address + pCpu->y;
}

uint16_t Absolute(cpu *pCpu){
    uint16_t address = pCpu->FetchNextByte();
    address |= pCpu->FetchNextByte() << 8;
    return address;
}

uint16_t AbsoluteX(cpu *pCpu){
    uint16_t address = pCpu->FetchNextByte();
    address |= pCpu->FetchNextByte() << 8;
    return address + pCpu->x;
}

uint16_t AbsoluteY(cpu *pCpu){
    uint16_t address = pCpu->FetchNextByte();
    address |= pCpu->FetchNextByte() << 8;
    return address + pCpu->y;
}

uint16_t IndirectX(cpu *pCpu){
    uint16_t pointer = pCpu->FetchNextByte();
    pointer |= pCpu->FetchNextByte() << 8;
    uint16_t address = (*pCpu->pMem)[pointer + pCpu->x];
    address |= (*pCpu->pMem)[pointer + pCpu->x + 1] << 8;
    return address;
}

uint16_t IndirectY(cpu *pCpu){
    uint16_t pointer = pCpu->FetchNextByte();
    pointer |= pCpu->FetchNextByte() << 8;
    uint16_t address = (*pCpu->pMem)[pointer];
    address |= (*pCpu->pMem)[pointer + 1] << 8;
    return address + pCpu->y;
}

// Opcodes

void ADC(cpu *pCpu, uint8_t value){
    uint8_t old_acc = pCpu->accumulator;
    pCpu->accumulator += value + pCpu->GetFlag(flags::Carry);
    if(pCpu->accumulator == 0) pCpu->SetFlag(flags::Zero, true);
    pCpu->SetFlag(flags::Overflow, old_acc > pCpu->accumulator);
    pCpu->SetFlag(flags::Carry, pCpu->accumulator & 0b10000000);
}

void AND(cpu *pCpu, uint8_t value){
    pCpu->accumulator = pCpu->accumulator & value;
    pCpu->SetFlag(flags::Zero, pCpu->accumulator == 0);
    pCpu->SetFlag(flags::Negative, pCpu->accumulator & 0b10000000);
}

void ASL(cpu *pCpu, uint8_t value){
    pCpu->accumulator = pCpu->accumulator << value;
    pCpu->SetFlag(flags::Zero, pCpu->accumulator == 0);
    pCpu->SetFlag(flags::Negative, pCpu->accumulator & 0b10000000);
    pCpu->SetFlag(flags::Carry, value & 0b10000000);
}

void LDA(cpu *pCpu, uint8_t value){
    pCpu->accumulator = value;
    pCpu->SetFlag(flags::Zero, pCpu->accumulator == 0);
    pCpu->SetFlag(flags::Negative, pCpu->accumulator & 0b10000000);
}

void LDX(cpu *pCpu, uint8_t value){
    pCpu->x = value;
    pCpu->SetFlag(flags::Zero, pCpu->x == 0);
    pCpu->SetFlag(flags::Negative, pCpu->x & 0b10000000);
}

void LDY(cpu *pCpu, uint8_t value){
    pCpu->y = value;
    pCpu->SetFlag(flags::Zero, pCpu->y == 0);
    pCpu->SetFlag(flags::Negative, pCpu->y & 0b10000000);
}

void STA(cpu *pCpu, uint16_t value){
    (*pCpu->pMem)[value] = pCpu->accumulator;
}

void STX(cpu *pCpu, uint16_t value){
    (*pCpu->pMem)[value] = pCpu->x;
}

void STY(cpu *pCpu, uint16_t value){
    (*pCpu->pMem)[value] = pCpu->y;
}

void CLC(cpu *pCpu, uint16_t value){
    pCpu->SetFlag(flags::Carry, false);
}

void CLD(cpu *pCpu, uint16_t value){
    pCpu->SetFlag(flags::Decimal, false);
}

void CLI(cpu *pCpu, uint16_t value){
    pCpu->SetFlag(flags::Interrupt_Disable, false);
}

void CLV(cpu *pCpu, uint16_t value){
    pCpu->SetFlag(flags::Overflow, false);
}

void SEC(cpu *pCpu, uint16_t value){
    pCpu->SetFlag(flags::Carry, true);
}

void SED(cpu *pCpu, uint16_t value){
    pCpu->SetFlag(flags::Decimal, true);
}

void SEI(cpu *pCpu, uint16_t value){
    pCpu->SetFlag(flags::Interrupt_Disable, true);
}

void DEC(cpu *pCpu, uint16_t value){
    int8_t result = --(*pCpu->pMem)[value];   
    pCpu->SetFlag(flags::Negative, result & 0b10000000);
    pCpu->SetFlag(flags::Zero, result == 0);
}

void DEX(cpu *pCpu, uint16_t value){
    pCpu->x--;   
    pCpu->SetFlag(flags::Negative, pCpu->x & 0b10000000);
    pCpu->SetFlag(flags::Zero, pCpu->x == 0);
}

void DEY(cpu *pCpu, uint16_t value){
    pCpu->y--;   
    pCpu->SetFlag(flags::Negative, pCpu->y & 0b10000000);
    pCpu->SetFlag(flags::Zero, pCpu->y == 0);
}

void BCC(cpu *pCpu){
    LOG_EXEC();;
    pCpu->ticks = 2;
    int8_t value = pCpu->FetchNextByte();
    if(pCpu->GetFlag(flags::Carry) == 0){
        pCpu->programCounter += value;
        pCpu->ticks++;
    }
}

void BCS(cpu *pCpu){
    LOG_EXEC();;
    pCpu->ticks = 2;
    int8_t value = pCpu->FetchNextByte();
    if(pCpu->GetFlag(flags::Carry) == 1){
        pCpu->programCounter += value;
        pCpu->ticks++;
    }
}

void BEQ(cpu *pCpu){
    LOG_EXEC();;
    pCpu->ticks = 2;
    int8_t value = pCpu->FetchNextByte();
    if(pCpu->GetFlag(flags::Zero) == 1){
        pCpu->programCounter += value;
        pCpu->ticks++;
    }
}

void BMI(cpu *pCpu){
    LOG_EXEC();;
    pCpu->ticks = 2;
    int8_t value = pCpu->FetchNextByte();
    if(pCpu->GetFlag(flags::Negative) == 1){
        pCpu->programCounter += value;
        pCpu->ticks++;
    }
}

void BNE(cpu *pCpu){
    LOG_EXEC();;
    pCpu->ticks = 2;
    int8_t value = pCpu->FetchNextByte();
    if(pCpu->GetFlag(flags::Zero) == 0){
        pCpu->programCounter += value;
        pCpu->ticks++;
    }
}

void BPL(cpu *pCpu){
    LOG_EXEC();;
    pCpu->ticks = 2;
    int8_t value = pCpu->FetchNextByte();
    if(pCpu->GetFlag(flags::Negative) == 0){
        pCpu->programCounter += value;
        pCpu->ticks++;
    }
}

void BVC(cpu *pCpu){
    LOG_EXEC();;
    pCpu->ticks = 2;
    int8_t value = pCpu->FetchNextByte();
    if(pCpu->GetFlag(flags::Overflow) == 0){
        pCpu->programCounter += value;
        pCpu->ticks++;
    }
}

void BVS(cpu *pCpu){
    LOG_EXEC();;
    pCpu->ticks = 2;
    int8_t value = pCpu->FetchNextByte();
    if(pCpu->GetFlag(flags::Overflow) == 1){
        pCpu->programCounter += value;
        pCpu->ticks++;
    }
}

// Realisation

CreateFunctionWithAllAddresingMode(ADC, Immediate, 2)
CreateFunctionWithAllAddresingMode(ADC, ZeroPage, 3)
CreateFunctionWithAllAddresingMode(ADC, ZeroPageX, 4)
CreateFunctionWithAllAddresingMode(ADC, Absolute, 4)
CreateFunctionWithAllAddresingMode(ADC, AbsoluteX, 4)
CreateFunctionWithAllAddresingMode(ADC, AbsoluteY, 4)
CreateFunctionWithAllAddresingMode(ADC, IndirectX, 6)
CreateFunctionWithAllAddresingMode(ADC, IndirectY, 5)

CreateFunctionWithAllAddresingMode(AND, Immediate, 2)
CreateFunctionWithAllAddresingMode(AND, ZeroPage, 3)
CreateFunctionWithAllAddresingMode(AND, ZeroPageX, 4)
CreateFunctionWithAllAddresingMode(AND, Absolute, 4)
CreateFunctionWithAllAddresingMode(AND, AbsoluteX, 4)
CreateFunctionWithAllAddresingMode(AND, AbsoluteY, 4)
CreateFunctionWithAllAddresingMode(AND, IndirectX, 6)
CreateFunctionWithAllAddresingMode(AND, IndirectY, 5)

CreateFunctionWithAllAddresingMode(LDA, Immediate, 2)
CreateFunctionWithAllAddresingMode(LDA, ZeroPage, 3)
CreateFunctionWithAllAddresingMode(LDA, ZeroPageX, 4)
CreateFunctionWithAllAddresingMode(LDA, Absolute, 4)
CreateFunctionWithAllAddresingMode(LDA, AbsoluteX, 4)
CreateFunctionWithAllAddresingMode(LDA, AbsoluteY, 4)
CreateFunctionWithAllAddresingMode(LDA, IndirectX, 6)
CreateFunctionWithAllAddresingMode(LDA, IndirectY, 5)

CreateFunctionWithAllAddresingMode(LDX, Immediate, 2)
CreateFunctionWithAllAddresingMode(LDX, Absolute, 4)
CreateFunctionWithAllAddresingMode(LDX, AbsoluteY, 4)
CreateFunctionWithAllAddresingMode(LDX, ZeroPage, 3)
CreateFunctionWithAllAddresingMode(LDX, ZeroPageY, 4)

CreateFunctionWithAllAddresingMode(LDY, Immediate, 2)
CreateFunctionWithAllAddresingMode(LDY, Absolute, 4)
CreateFunctionWithAllAddresingMode(LDY, AbsoluteX, 4)
CreateFunctionWithAllAddresingMode(LDY, ZeroPage, 3)
CreateFunctionWithAllAddresingMode(LDY, ZeroPageX, 4)

CreatePointerFunction(STA, Absolute, 4)
CreatePointerFunction(STA, AbsoluteX, 5)
CreatePointerFunction(STA, AbsoluteY, 5)
CreatePointerFunction(STA, ZeroPage, 3)
CreatePointerFunction(STA, ZeroPageX, 4)
CreatePointerFunction(STA, IndirectX, 6)
CreatePointerFunction(STA, IndirectY, 6)

CreateFunctionWithAllAddresingMode(STX, Absolute, 4)
CreateFunctionWithAllAddresingMode(STX, ZeroPage, 3)
CreateFunctionWithAllAddresingMode(STX, ZeroPageY, 4)

CreateFunctionWithAllAddresingMode(STY, Absolute, 4)
CreateFunctionWithAllAddresingMode(STY, ZeroPage, 3)
CreateFunctionWithAllAddresingMode(STY, ZeroPageX, 4)

CreateFunctionWithAllAddresingMode(CLC, Implied, 2)
CreateFunctionWithAllAddresingMode(CLD, Implied, 2)
CreateFunctionWithAllAddresingMode(CLI, Implied, 2)
CreateFunctionWithAllAddresingMode(CLV, Implied, 2)
CreateFunctionWithAllAddresingMode(SEC, Implied, 2)
CreateFunctionWithAllAddresingMode(SED, Implied, 2)
CreateFunctionWithAllAddresingMode(SEI, Implied, 2)

CreatePointerFunction(DEC, Absolute, 6)
CreatePointerFunction(DEC, AbsoluteX, 7)
CreatePointerFunction(DEC, ZeroPage, 5)
CreatePointerFunction(DEC, ZeroPageX, 6)

CreateFunctionWithAllAddresingMode(DEX, Implied, 2)
CreateFunctionWithAllAddresingMode(DEY, Implied, 2)

std::array<instruction, 256> functionTable;

std::unordered_map<uint8_t, instruction> mapTable{
    {0x69, ADC_Immediate},
    {0x65, ADC_ZeroPage},
    {0x75, ADC_ZeroPageX},
    {0x6D, ADC_Absolute},
    {0x7D, ADC_AbsoluteX},
    {0x79, ADC_AbsoluteY},
    {0x61, ADC_IndirectX},
    {0x71, ADC_IndirectY},

    {0x29, AND_Immediate},
    {0x25, AND_ZeroPage},
    {0x35, AND_ZeroPageX},
    {0x2D, AND_Absolute},
    {0x3D, AND_AbsoluteX},
    {0x39, AND_AbsoluteY},
    {0x21, AND_IndirectX},
    {0x31, AND_IndirectY},

    {0xA9, LDA_Immediate},
    {0xA5, LDA_ZeroPage},
    {0xB5, LDA_ZeroPageX},
    {0xAD, LDA_Absolute},
    {0xBD, LDA_AbsoluteX},
    {0xB9, LDA_AbsoluteY},
    {0xA1, LDA_IndirectX},
    {0xB1, LDA_IndirectY},

    {0xA2, LDX_Immediate},
    {0xAE, LDX_Absolute},
    {0xBE, LDX_AbsoluteY},
    {0xA6, LDX_ZeroPage},
    {0xB6, LDX_ZeroPageY},

    {0xA0, LDY_Immediate},
    {0xAC, LDY_Absolute},
    {0xBC, LDY_AbsoluteX},
    {0xA4, LDY_ZeroPage},
    {0xB4, LDY_ZeroPageX},

    {0x8D, STA_Absolute},
    {0x9D, STA_AbsoluteX},
    {0x99, STA_AbsoluteY},
    {0x85, STA_ZeroPage},
    {0x95, STA_ZeroPageX},
    {0x81, STA_IndirectX},
    {0x91, STA_IndirectY},

    {0x8E, STX_Absolute},
    {0x86, STX_ZeroPage},
    {0x96, STX_ZeroPageY},

    {0x8C, STY_Absolute},
    {0x84, STY_ZeroPage},
    {0x94, STY_ZeroPageX},

    {0x18, CLC_Implied},
    {0xD8, CLD_Implied},
    {0x58, CLI_Implied},
    {0xB8, CLV_Implied},
    {0x38, SEC_Implied},
    {0xF8, SED_Implied},
    {0x78, SEI_Implied},

    {0xCE, DEC_Absolute},
    {0xDE, DEC_AbsoluteX},
    {0xC6, DEC_ZeroPage},
    {0xD6, DEC_ZeroPageX},

    {0xCA, DEX_Implied},
    {0x88, DEY_Implied},

    {0x90, BCC},
    {0xB0, BCS},
    {0xF0, BEQ},
    {0x30, BMI},
    {0xD0, BNE},
    {0x10, BPL},
    {0x50, BVC},
    {0x70, BVS},
};

}