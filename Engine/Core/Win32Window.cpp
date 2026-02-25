#include "Win32Window.h"


namespace Craft
{


    Win32Window::Win32Window(uint32_t width, uint32_t height, HINSTANCE instance, WNDPROC messageProcedure)
        : width(width), height(height),
        instance(instance),
        messageProcedure(messageProcedure)
	{
	}

    Win32Window::~Win32Window()
	{
        //unregistera
        UnregisterClass(classname.c_str(), instance);
	}

	bool Win32Window::Initialize()
	{


        WNDCLASS wc = {};
        wc.lpfnWndProc = messageProcedure;
        wc.hInstance = instance;
        wc.lpszClassName = classname.c_str();


        if (!RegisterClass(&wc)) {
            return 0;
        }

        // Create the window.


        RECT rect = {};
        rect.left = 0;
        rect.top = 0;
        rect.right = width;
        rect.bottom = height;
        AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);


        uint32_t windowWidth = rect.right - rect.left;
        uint32_t windowHeight = rect.bottom - rect.top;


        //창 생성 위치 가운데로.
        uint32_t positionX = (GetSystemMetrics(SM_CXSCREEN) - windowWidth) / 2;
        uint32_t positionY = (GetSystemMetrics(SM_CYSCREEN) - windowHeight) / 2;

         handle = CreateWindow(
            classname.c_str(),                     // Window class
            title.c_str(),    // Window text
            WS_OVERLAPPEDWINDOW,            // Window style

            // Size and position
            positionX, positionY, width, height,

            nullptr,       // Parent window    
            nullptr,       // Menu
            instance,  // Instance handle
            nullptr        // Additional application data
        );

        if (!handle)
        {
            return false;
        }


        // 창의 클라이언트 영역 크기 구하기.
        //RECT rect2;
        //GetClientRect(hwnd, &rect2);


        ShowWindow(handle, SW_SHOW);


		return true;
	}

}