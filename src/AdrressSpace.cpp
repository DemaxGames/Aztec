#include "AddressSpace.h"

#include <iostream>

namespace nes{

unsigned char& Memory::operator[](size_t addr){
    if(addr >= (16 * 1024)){
        std::cerr << "ERROR: in set function, memory address is out of boundaries: 0x" << std::hex << addr << "\n"; 
        return mem[16 * 1024 - 1];
    }

    return mem[addr];
}

const unsigned char& Memory::operator[](size_t addr) const{
    if(addr >= (16 * 1024)){
        std::cerr << "ERROR: in get function, memory address is out of boundaries: 0x" << std::hex << addr << "\n"; 
        return mem[16 * 1024 - 1];
    }

    return mem[addr];
}

}