#include <DX3D/Graphics/DeviceContext.h>
#include <DX3D/Graphics/SwapChain.h>

dx3d::DeviceContext::DeviceContext(const GraphicsResourceDesc& gDesc)
	: GraphicsResource(gDesc)
{
	DX3DGrraphicsLogThrowOnFail(
		m_Device.CreateDeferredContext(0, &m_Context),
		"CreateDeferredContext failed."
	);
}

void dx3d::DeviceContext::ClearAndSetBackBuffer(const SwapChain& swapChain, const Vec4& color) {
	f32 fColor[] = { color.x, color.y, color.z, color.w };
	auto rtv = swapChain.m_RTV.Get();
	m_Context->ClearRenderTargetView(rtv, fColor);
	m_Context->OMSetRenderTargets(1, &rtv, nullptr);
}