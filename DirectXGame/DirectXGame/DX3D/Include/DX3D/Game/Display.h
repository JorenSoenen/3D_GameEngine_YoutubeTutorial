#pragma once
#include <DX3D/Window/Window.h>
//#include <DX3D/Core/Common.h>

namespace dx3d {
	class Display final : public Window {
	public:
		explicit Display(const DisplayDesc& desc);

		SwapChain& GetSwapChain() const noexcept;

	private:
		SwapChainPtr m_SwapChain{};
	};
}