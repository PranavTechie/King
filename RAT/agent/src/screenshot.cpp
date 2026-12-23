#include "screenshot.h"
#include "base64.h"
#include <windows.h>
#include <vector>
#include <cstring>

std::string capture_screenshot_b64() {
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    HBITMAP bmp = CreateCompatibleBitmap(screen, w, h);
    SelectObject(mem, bmp);
    BitBlt(mem, 0, 0, w, h, screen, 0, 0, SRCCOPY);
    BITMAPINFOHEADER bi{sizeof(bi), w, -h, 1, 24, BI_RGB};
    std::vector<unsigned char> pixels(w * h * 3);
    GetDIBits(mem, bmp, 0, h, pixels.data(), reinterpret_cast<BITMAPINFO*>(&bi), DIB_RGB_COLORS);
    BITMAPFILEHEADER bf{};
    bf.bfType = 0x4D42;
    bf.bfOffBits = sizeof(bf) + sizeof(bi);
    bf.bfSize = bf.bfOffBits + pixels.size();
    std::vector<unsigned char> file(bf.bfSize);
    memcpy(file.data(), &bf, sizeof(bf));
    memcpy(file.data() + sizeof(bf), &bi, sizeof(bi));
    memcpy(file.data() + bf.bfOffBits, pixels.data(), pixels.size());
    DeleteObject(bmp); DeleteDC(mem); ReleaseDC(nullptr, screen);
    return base64_encode(file.data(), file.size());
}
