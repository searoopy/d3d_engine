#include <windows.h>
#include <string>

#include "Core/Win32WIndow.h"
#include "Graphics/GraphicsContext.h"

//콜백 함수.
//창 메시지 처리할 떄 사용.
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

//int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)

int main()
{
    // Register the window class.

    //운영체제에 창 등록할때 사용할 클래스 이름 - 유일해야함.



    uint32_t width = 1280;
    uint32_t height = 800;


    HINSTANCE hInstance = GetModuleHandle(nullptr);

    // Run the message loop.

    Craft::Win32Window window(
        width, height,
        hInstance,
        WindowProc
    );



    if (!window.Initialize())
        return -1;



    Craft::GraphicsContext context;
    context.Initialize(width, height, window);



    MSG msg = { };
    while (msg.message != WM_QUIT)
    {


        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            //전달 받은 메시지를 적절하게 변환
            TranslateMessage(&msg);

            //변환한 메시지를 처리함수에 전달
            DispatchMessage(&msg);
        }
        //창 메시지가 없으면 엔진 로직 처리.
        else
        {

        }
    }

    return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        // All painting occurs here, between BeginPaint and EndPaint.

        FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW + 1));

        EndPaint(hwnd, &ps);
    }
    return 0;

    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}



