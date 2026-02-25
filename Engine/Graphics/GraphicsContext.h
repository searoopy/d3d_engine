#pragma once



#include <d3d11.h>	//다이렉트 11일반적인 내용
#include <dxgi.h>   //dxgi장치 관련(슽왑체인)


#include <string>



namespace Craft
{
	class Win32Window;


	class GraphicsContext
	{
	public:

		GraphicsContext();
		~GraphicsContext();

		//초기화
		void Initialize(
			uint32_t width,
			uint32_t height,
			const Win32Window& window
		);


	private:

		//장치류
		//dircet3d 리소스는 포인터로만 라룰수 있음
		//생성 /해제를 api에 요청.
		ID3D11Device* device = nullptr;
		ID3D11DeviceContext* context = nullptr;
		IDXGISwapChain* swapChain = nullptr;



		//뷰포트
		D3D11_VIEWPORT viewport = {};


		//화면 크기.
		uint32_t width = 0;
		uint32_t height = 0;
	};



}