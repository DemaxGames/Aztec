#include "Window.h"

RGBQUAD rgbquad[1];

LRESULT Window::HandleMessage(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam){
    switch (uMsg)
    {
    case WM_CLOSE:
        close = true;
        DestroyWindow(hwnd);
        return 0;
        break;
    case WM_LBUTTONDOWN:
        return 0;
        break;
    case WM_SIZE:
        {
            UINT width = LOWORD(lParam);
            UINT height = HIWORD(lParam);
            
            Reset(width, height);

            return 0;
        }
        break;
    case WM_MOVE:
        return 0;
        break;
    case WM_LBUTTONUP:
        return 0;
        break;

    case WM_RBUTTONDOWN:
        return 0;
        break;
    case WM_RBUTTONUP:
        return 0;
        break;
    case WM_SYSKEYDOWN:
        return 0;
        break;
    case WM_KEYDOWN:
        return 0;
        break;

    case WM_SYSKEYUP:
        return 0;
        break;
    case WM_KEYUP:
        return 0;
        break;

    case WM_PAINT:
        {  
            PAINTSTRUCT ps;
            HDC deviceContext = BeginPaint(hwnd, &ps);
            HDC hdc = GetDC(hwnd);
            
            StretchDIBits(hdc,
                0, 0, width, height,
                0, 0, width, height,
                buffer, &bitmapInfo,
                DIB_RGB_COLORS, SRCCOPY);

            std::cout << buffer << " " << width << " " << height << "\n";
            ReleaseDC(hwnd, hdc);
            EndPaint(hwnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}

LRESULT CALLBACK Window::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    Window* pThis = nullptr;

    if(uMsg == WM_NCCREATE){
        CREATESTRUCT* pCreate = reinterpret_cast<CREATESTRUCT*>(lParam);
        pThis = reinterpret_cast<Window*>(pCreate->lpCreateParams);

        SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));
    } else{
        pThis = reinterpret_cast<Window*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    }

    if(pThis) {
        return pThis->HandleMessage(hwnd, uMsg, wParam, lParam);
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

Window::Window(std::string name, int width, int height){
    this->name = name;

    close = false;
    buffer = new UINT32[1920 * 1080];
    Reset(width, height);
    
    HINSTANCE hInstance = GetModuleHandle(nullptr);
    

    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "Window Class";

    RegisterClass(&wc);

    hwnd = CreateWindowEx(
        0,
        wc.lpszClassName,
        (LPSTR)this->name.data(),
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, this->width, this->height, 
        nullptr,
        nullptr,
        hInstance,
        this
    );

    
    ShowWindow(hwnd, SW_SHOWNORMAL);
}

Window::~Window(){

}

void Window::Reset(int width, int height){
    this->width = width;
    this->height = height;

    std::cout << "REALLOCATING\n";

    bitmapInfo.bmiColors[0] = RGBQUAD();

    bitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFO);
    bitmapInfo.bmiHeader.biWidth = width;
    bitmapInfo.bmiHeader.biHeight = -height;
    bitmapInfo.bmiHeader.biPlanes = 1;
    bitmapInfo.bmiHeader.biBitCount = 32;
    bitmapInfo.bmiHeader.biCompression = BI_RGB;

    std::cout << "RESET!!!\n";
}

void Window::DrawAt(int x, int y, int r, int g, int b){
    x = x % width;
    y = y % height;
    buffer[x + y * width] = (r << 16) | (g << 8) | b;
}

void Window::DrawAt(iPoint p){
    DrawAt(p.x, p.y, p.r, p.g, p.b);
}

void Window::Update(){
    MSG msg{};
    SendMessage(hwnd, WM_PAINT, 0, 0);
    while(PeekMessage(&msg, hwnd, 0, 0, PM_REMOVE)){
        if(msg.message == WM_QUIT){
            close = true;
            break;
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

bool Window::ShouldClose(){
    return close;
}