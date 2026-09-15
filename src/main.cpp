#include <iostream>
#include <chrono>

#include "Window.h"
#include "vec.h"
#include "nes.h"
#include "Perlin.h"

int main(){
    std::cout << "Hello NES!\n";

    Window* pWindow = new Window("Something", 1280, 720);

    auto start = std::chrono::high_resolution_clock::now();
    
    iPoint p;
    Perlin noise;

    nes::Memory mem;
    mem[0x0] = 0x69;
    mem[0x1] = 0x5; // ADC #5

    mem[0x2] = 0x65;
    mem[0x3] = 0x5; // ADC (5)

    mem[0x4] = 0x75;
    mem[0x5] = 0x5; // ADC (5)

    mem[0x6] = 0x6D;
    mem[0x7] = 0x5;
    mem[0x8] = 0x0;    // ADC (5)

    mem[0x9] = 0x7D;
    mem[0xA] = 0x5;
    mem[0xB] = 0x0;

    nes::cpu processor(&mem);

    processor.PowerUp();

    for(int i = 0; i < 2000; i++) {
        processor.Tick();
    }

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