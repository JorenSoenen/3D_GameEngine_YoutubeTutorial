#include <DX3D/Graphics/GraphicsDevice.h>
#include <DX3D/Graphics/GraphicsLogUtils.h>
#include <DX3D/Graphics/SwapChain.h>
#include <DX3D/Graphics/DeviceContext.h>
#include <DX3D/Graphics/ShaderBinary.h>
#include <DX3D/Graphics/GraphicsPipelineState.h>
#include <DX3D/Graphics/VertexBuffer.h>
using namespace dx3d;

dx3d::GraphicsDevice::GraphicsDevice(const GraphicsDeviceDesc& desc)
	:Base(desc.base)
{
	D3D_FEATURE_LEVEL featureLevel{};
	UINT createDeviceFlags{};

#ifdef _DEBUG
	createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif // _DEBUG

	DX3DGraphicsLogThrowOnFail(D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, createDeviceFlags,
		NULL, 0, D3D11_SDK_VERSION,
		&m_D3dDevice, &featureLevel, &m_D3dContext),
		"Direct3D11 initialization failed.");

	DX3DGraphicsLogThrowOnFail(
		m_D3dDevice->QueryInterface(IID_PPV_ARGS(&m_DxgiDevice)),
		"QueryInterface failed to retrieve IDXGIDevice."
	);
	DX3DGraphicsLogThrowOnFail(
		m_DxgiDevice->GetParent(IID_PPV_ARGS(&m_DxgiAdapter)),
		"QueryInterface failed to retrieve IDXGIAdapter."
	);
	DX3DGraphicsLogThrowOnFail(
		m_DxgiAdapter->GetParent(IID_PPV_ARGS(&m_DxgiFactory)),
		"QueryInterface failed to retrieve IDXGIFactory."
	);
}

dx3d::GraphicsDevice::~GraphicsDevice() {

}

SwapChainPtr dx3d::GraphicsDevice::CreateSwapChain(const SwapChainDesc& desc) const {
	return std::make_shared<SwapChain>(desc, GetGraphicsResourceDesc());
}

DeviceContextPtr dx3d::GraphicsDevice::CreateDeviceContext() {
	return std::make_shared<DeviceContext>(GetGraphicsResourceDesc());
}

ShaderBinaryPtr dx3d::GraphicsDevice::CompileShader(const ShaderCompileDesc& desc)
{
	return std::make_shared<ShaderBinary>(desc, GetGraphicsResourceDesc());
}

GraphicsPipelineStatePtr dx3d::GraphicsDevice::CreateGraphicsPipelineState(const GraphicsPipelineStateDesc& desc) {
	return std::make_shared<GraphicsPipelineState>(desc, GetGraphicsResourceDesc());
}

VertexBufferPtr dx3d::GraphicsDevice::CreateVertexBuffer(const VertexBufferDesc& desc) {
	return std::make_shared<VertexBuffer>(desc, GetGraphicsResourceDesc());
}

void dx3d::GraphicsDevice::ExecuteCommandList(DeviceContext& context) {
	Microsoft::WRL::ComPtr<ID3D11CommandList> list{};
	DX3DGraphicsLogThrowOnFail(
		context.m_Context->FinishCommandList(false, &list),
		"FinishCommandList failed."
	);
	m_D3dContext->ExecuteCommandList(list.Get(), false);
}

GraphicsResourceDesc dx3d::GraphicsDevice::GetGraphicsResourceDesc() const noexcept {
	return { {m_Logger}, shared_from_this(), *m_D3dDevice.Get(), *m_DxgiFactory.Get()};
}
