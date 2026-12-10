#include <DX3D/Graphics/SwapChain.h>

dx3d::SwapChain::SwapChain(const SwapChainDesc& desc, const GraphicsResourceDesc& gDesc)
	:GraphicsResource(gDesc),
	m_Size{ desc.winSize }
{
	if (!desc.winHandle) DX3DLogThrowInvalidArg("No window handle provided.");

	DXGI_SWAP_CHAIN_DESC dxgiDesc{};
	dxgiDesc.BufferDesc.Width = std::max(1, desc.winSize.width);
	dxgiDesc.BufferDesc.Height = std::max(1, desc.winSize.height);
	dxgiDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	dxgiDesc.BufferCount = 2;
	dxgiDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;

	dxgiDesc.OutputWindow = static_cast<HWND>(desc.winHandle);
	dxgiDesc.SampleDesc.Count = 1;
	dxgiDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
	dxgiDesc.Windowed = TRUE;

	DX3DGraphicsLogThrowOnFail(
		m_Factory.CreateSwapChain(&m_Device, &dxgiDesc, &m_SwapChain),
		"CreateSwapChain failed."
	);

	ReloadBuffers();
}

dx3d::Rect dx3d::SwapChain::GetSize() const noexcept {
	return m_Size;
}

void dx3d::SwapChain::Present(bool vSync) {
	DX3DGraphicsLogThrowOnFail(
		m_SwapChain->Present(vSync, 0),
		"Present failed."
	);
}

void dx3d::SwapChain::ReloadBuffers() {
	Microsoft::WRL::ComPtr<ID3D11Texture2D> buffer{};
	DX3DGraphicsLogThrowOnFail(
		m_SwapChain->GetBuffer(0, IID_PPV_ARGS(&buffer)),
		"GetBuffer failed."
	);
	DX3DGraphicsLogThrowOnFail(
		m_Device.CreateRenderTargetView(buffer.Get(), nullptr, &m_RTV),
		"CreateRenderTargetView failed."
	);
}