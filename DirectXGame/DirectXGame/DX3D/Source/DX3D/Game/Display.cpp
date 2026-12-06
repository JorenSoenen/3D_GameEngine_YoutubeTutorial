#include <DX3D/Game/Display.h>
#include <DX3D/Graphics/GraphicsDevice.h>

dx3d::Display::Display(const DisplayDesc& desc)
	:Window(desc.window)
{
	m_SwapChain = desc.graphicsDevice.CreateSwapChain({ m_Handle, m_Size });
}

dx3d::SwapChain& dx3d::Display::GetSwapChain() const noexcept {
	return *m_SwapChain;
}
