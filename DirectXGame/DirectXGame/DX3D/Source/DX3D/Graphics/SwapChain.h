#pragma once
#include <DX3D/Graphics/GraphicsResource.h>

namespace dx3d {
	class SwapChain final : public GraphicsResource {
	public:
		explicit SwapChain(const SwapChainDesc& desc, const GraphicsResourceDesc& gDesc);
		Rect GetSize() const noexcept;
		void Present(bool vSync = false);
		
	private:
		void ReloadBuffers();

	private:
		Microsoft::WRL::ComPtr<IDXGISwapChain> m_SwapChain{};
		Microsoft::WRL::ComPtr<ID3D11RenderTargetView> m_RTV{};
		Rect m_Size{};

		friend class DeviceContext;
	};
}