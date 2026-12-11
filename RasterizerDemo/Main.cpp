#include <Windows.h>
#include <iostream>
#include <d3d11.h>
#include <DirectXMath.h>
#include <chrono>

#include "WindowHelper.h"
#include "D3D11Helper.h"
#include "PipelineHelper.h"
#include "ConstantBufferHelper.h"
#include "MatricesHelper.h"

#include "VertexBufferD3D11.h"
#include "IndexBufferD3D11.h"
#include "ConstantBufferD3D11.h"
#include "DepthBufferD3D11.h"

#include "RenderTargetD3D11.h"

#include "ShaderResourceTextureD3D11.h"
#include "SamplerD3D11.h"

#include "ShaderD3D11.h"

#include "InputLayoutD3D11.h"

#define _CRTDBG_MAP_ALLOC

using namespace DirectX;

void Render(ID3D11DeviceContext* immediateContext, ID3D11RenderTargetView* rtv,
			const DepthBufferD3D11& depthbuffer, D3D11_VIEWPORT& viewport, const ShaderD3D11& vShader,
	const ShaderD3D11& pShader, const InputLayoutD3D11& inputLayout, const VertexBufferD3D11& vertexBuffer, const IndexBufferD3D11& indexBuffer,
	       const ShaderResourceTextureD3D11& texture, const SamplerD3D11& sampler)
{
	float clearColour[4] = { 0, 0, 0, 0 };
	immediateContext->ClearRenderTargetView(rtv, clearColour);
	immediateContext->ClearDepthStencilView(depthbuffer.GetDSV(0), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1, 0);

	UINT stride = vertexBuffer.GetVertexSize();
	UINT offset = 0;

	ID3D11Buffer* VertexBuffer = vertexBuffer.GetBuffer();

	immediateContext->IASetVertexBuffers(0, 1, &VertexBuffer, &stride, &offset);
	immediateContext->IASetIndexBuffer(indexBuffer.GetBuffer(), DXGI_FORMAT_R32_UINT, 0);
	immediateContext->IASetInputLayout(inputLayout.GetInputLayout());
	immediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	vShader.BindShader(immediateContext);

	immediateContext->RSSetViewports(1, &viewport);

	pShader.BindShader(immediateContext);

	//Bind the shader resource view to the PS stage (t0)
	ID3D11ShaderResourceView* srv = texture.GetSRV();
	immediateContext->PSSetShaderResources(0, 1, &srv);

	//Bind the sampler state to the PS stage (s0)
	ID3D11SamplerState* samplerState = sampler.GetSamplerState();
	immediateContext->PSSetSamplers(0, 1, &samplerState);

	immediateContext->OMSetRenderTargets(1, &rtv, depthbuffer.GetDSV(0));

	immediateContext->DrawIndexed(static_cast<UINT>(indexBuffer.GetNrOfIndices()), 0, 0);
}

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPWSTR    lpCmdLine,
	_In_ int       nCmdShow)
{
	const UINT WIDTH = 1024;
	const UINT HEIGHT = 576;
	HWND window;

	if (!SetupWindow(hInstance, WIDTH, HEIGHT, nCmdShow, window))
	{
		std::cerr << "Failed to setup window!" << std::endl;
		return -1;
	}

	ID3D11Device* device;
	ID3D11DeviceContext* immediateContext;

	IDXGISwapChain* swapChain;

	ID3D11RenderTargetView* rtv;

	ShaderResourceTextureD3D11 texture;
	SamplerD3D11 sampler;

	DepthBufferD3D11 depthBuffer;

	D3D11_VIEWPORT viewport;

	ShaderD3D11 vShader;
	ShaderD3D11 pShader;

	InputLayoutD3D11 inputLayout;

	VertexBufferD3D11 vertexBuffer;
	IndexBufferD3D11 indexBuffer;

	ConstantBufferD3D11 VSConstBuffer;
	ConstantBufferD3D11 PSConstBuffer;

	//setting up d3d11
	if (!SetupD3D11(WIDTH, HEIGHT, window, device, immediateContext, swapChain, rtv, depthBuffer, viewport))
	{
		std::cerr << "Failed to setup d3d11!" << std::endl;
		return -1;
	}



	//setting up various things lmao
	if (!SetupPipeline(device, vertexBuffer, indexBuffer, vShader, pShader, inputLayout,
		texture, sampler))
	{
		std::cerr << "Failed to setup pipeline!" << std::endl;
		return -1;
	}

	//setting up constantbuffers
	float angle = 0.0f;	
	XMFLOAT4X4 matrixList[2]{};
	if (!SetupConstantBuffer(device, VSConstBuffer, PSConstBuffer, WIDTH, HEIGHT, angle,matrixList))
	{
		std::cerr << "Failed to setup pipeline!" << std::endl;
		return -1;
	}

	ID3D11Buffer* VSBuffer = VSConstBuffer.GetBuffer();
	ID3D11Buffer* PSBuffer = PSConstBuffer.GetBuffer();

	immediateContext->VSSetConstantBuffers(0, 1, &VSBuffer);
	immediateContext->PSSetConstantBuffers(0, 1, &PSBuffer);

	MSG msg = { };
	
	//Window looper
	while (!(GetKeyState(VK_ESCAPE) & 0x8000) && msg.message != WM_QUIT)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	
		if (GetKeyState('A') & 0x8000)
		{
			angle += 0.0001f;
		}

		if (GetKeyState('D') & 0x8000)
		{
			angle += -0.0001f;
		}

		UpdateAngle(angle);

		DirectX::XMStoreFloat4x4(&matrixList[0], CreateWordlMatrix(angle));

		VSConstBuffer.UpdateBuffer(immediateContext, matrixList);

		Render(immediateContext, rtv, depthBuffer, viewport,
			vShader, pShader, inputLayout, vertexBuffer, indexBuffer, texture, sampler);

		swapChain->Present(0, 0);
	}

	/*vertexBuffer.~VertexBufferD3D11();*/  //destuctor calls itself automatically
	//VS and PS constantbuffer are destroyed by themselves
	rtv->Release();
	swapChain->Release();
	immediateContext->Release();
	device->Release();

	_CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_DEBUG);
	_CrtDumpMemoryLeaks();

	return 0;
}