#pragma once

#include "vec.h"
#include <string>
#include <windef.h>
#include <wingdi.h>
#include <winuser.h>
#include <windows.h>
#include <iostream>
#include <thread>

class Window{
public:
    std::string name;
    int width, height;
    UINT32* buffer;
    HWND hwnd;
    BITMAPINFO bitmapInfo;
    bool close;

    LRESULT HandleMessage(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    Window(std::string name, int width, int height);
    ~Window();
    void Reset(int width, int height);
    void DrawAt(int x, int y, int r, int g, int b);
    void DrawAt(iPoint p);
    void Update();
    bool ShouldClose();

};