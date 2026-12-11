#pragma once

#include <Windows.h>
#include <d3d11.h>
#include <iostream>

#include "DepthBufferD3D11.h"

bool SetupD3D11(UINT width, UINT height, HWND window, ID3D11Device *& device, ID3D11DeviceContext *& immediateContext, IDXGISwapChain *& swapChain, ID3D11RenderTargetView *& rtv, DepthBufferD3D11& depthBuffer, D3D11_VIEWPORT & viewport);
