#include <iostream>
#include <chrono>

#include "Window.h"
#include "vec.h"
#include "nes.h"

int main(){
    std::cout << "Hello NES!\n";

    Window* pWindow = new Window("Something", 1280, 720);

    iPoint p{0, 0, 0, 0, 0};

    
    nes::memory[0x0800] = 67;
    std::cout << "nes::memory[0x0800]: " << (int)nes::memory[0x0800] << "\n";
    std::cout << "nes::memory[0x0801]: " << (int)nes::memory[0x0801] << "\n";

    nes::memory[0x10800] = 12;

    // auto start = std::chrono::high_resolution_clock::now();
    
    // int s = 0;
    // while(!pWindow->ShouldClose()) {
    //     pWindow->Update();
    //     for(int i = 0; i < 1280*720; i++){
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
    //         p.r = p.x;
    //         p.g = p.y;
    //     }
    //     auto end = std::chrono::high_resolution_clock::now();
    //     std::chrono::duration<double> diff = end - start; 
    //     std::cout << "Frame time: " << diff.count() * 1000.0 << "ms\n";
    //     start = end;
    // }

    return 0;
}