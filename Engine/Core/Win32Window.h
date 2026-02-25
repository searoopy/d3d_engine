#pragma once

#include <Windows.h>
#include <string>
#include <stdint.h>


namespace Craft
{
	class Win32Window
	{



	public:
		Win32Window(
		uint32_t width =1280,
			uint32_t height = 800,
			HINSTANCE instance = nullptr,
			WNDPROC messageProcedure = nullptr);

		~Win32Window();


		//초기화 함수.
		bool Initialize();



		inline uint32_t Width() const { return width;  }
		inline uint32_t Height() const { return height;  }
		inline HWND Handle() const { return handle;  }



	private:
		std::wstring title= L"Craft Engine";

		std::wstring classname = L"craft engine class";



		//크기
		uint32_t width = 0;
		uint32_t height = 0;



		HWND handle = nullptr;

		HINSTANCE instance = nullptr;
		WNDPROC messageProcedure = nullptr;


	};


}

