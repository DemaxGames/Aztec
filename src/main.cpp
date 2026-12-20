#include <iostream>
#include <chrono>

#include "vec.h"
#include "nes.h"
#include "Perlin.h"

#include <array>
#include <cstdint>

#include <array>
#include <cstdint>

constexpr std::array<std::uint8_t, 19> kBench6502 = {
    0xA9, 0xFF, // LDA #$FF   (outer counter = 255)
    0x85, 0x00, // STA $00
    0xA0, 0xFF, // LDY #$FF   (middle counter = 255)
    0xA2, 0xFF, // LDX #$FF   (inner counter = 255)
    0xCA,       // DEX
    0xD0, 0xFD, // BNE -$03   (back to DEX)
    0x88,       // DEY
    0xD0, 0xF8, // BNE -$08   (back to LDX #$FF)
    0xC6, 0x00, // DEC $00
    0xD0, 0xF2, // BNE -$0E   (back to LDY #$FF)
    0x00,       // BRK
};


int main(){
    std::cout << "Hello NES!\n";


    auto start = std::chrono::high_resolution_clock::now();
    
    constexpr double kInstructions = 33358847.0;
    constexpr double kCycles = 83299834.0;

    Perlin noise;

    nes::Memory mem;
    for(int i = 0; i < kBench6502.size(); i++){
        mem[i] = kBench6502[i];
    }

    nes::cpu processor(&mem);

    mem[0xF000] = 0;
    processor.PowerUp();


    auto t0 = std::chrono::steady_clock::now();
    for(int i = 0; !processor.Halted(); i++) {
        processor.Tick();
        // if(mem[0xF000] != 0){
        //     std::putchar(mem[0xF000]);
        //     mem[0xF000] = 0;
        // }

    }

    auto t1 = std::chrono::steady_clock::now();

    double secs = std::chrono::duration<double>(t1 - t0).count();
    double mips = (kInstructions / secs) / 1e6;
    double mhz  = (kCycles / secs) / 1e6;

    std::printf("Time: %.4f s | %.2f MIPS | %.2f effective MHz (%.1fx NES)\n",
                secs, mips, mhz, mhz / 1.789773);

    // std::cout << "Render start!\n";

    // for(int i = 0; i < 1280*720; i++){
    //     pWindow->DrawAt(p);
    //     p.x++;
    //     if(p.x > pWindow->width){
    //         p.x = 0;
    //         p.y++;
    //     }
    //     if(p.y > pWindow->height){
    //         p.x = 0;
    //         p.y = 0;
    //     }
    //     // p.r = p.g = p.b = (unsigned char)(noise.GetNoise((float)p.x / 130.f, (float)p.y / 130.f));
    //     p.r = (int)noise.GetNoise(p.x / 150.f, p.y / 150.f);
    //     p.g = (int)noise.GetNoise(-p.x / 150.f, -p.y / 150.f);
    //     p.b = (int)noise.GetNoise(-p.x / 150.f - 1293982, p.y / 150.f + 1283821);
    // }

    // int s = 0;
    // while(!pWindow->ShouldClose()) {
    //     pWindow->Update();
    //     for(int i = 0; i < pWindow->width * pWindow->height; i++){
    //         pWindow->DrawAt(p);
    //         p.x++;
    //         if(p.x > pWindow->width){
    //             p.x = 0;
    //             p.y++;
    //         }
    //         if(p.y > pWindow->height){
    //             p.x = 0;
    //             p.y = 0;
    //         }
    //         // p.r = p.g = p.b = (unsigned char)(noise.GetNoise((float)p.x / 130.f, (float)p.y / 130.f));
    //         vec2 v{(float)p.x, (float)p.y};
    //         float color = noise.GetNoise(v.x / 50.f, v.y / 50.f);
    //         color *= color;
    //         color *= color;
    //         p.r = p.g = p.b = (int)(color * 255.);
    //     }
    //     if(s % 10 == 0){
    //         shift();
    //     }
    //     auto end = std::chrono::high_resolution_clock::now();
    //     std::chrono::duration<double> diff = end - start; 
    //     // std::cout << "Frame time: " << diff.count() * 1000.0 << "ms\n";
    //     start = end;
    //     s++;
    // }

    return 0;
}