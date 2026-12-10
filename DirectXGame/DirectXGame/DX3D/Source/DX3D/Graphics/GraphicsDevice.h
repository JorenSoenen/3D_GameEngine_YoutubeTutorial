#pragma once
#include <DX3D/Graphics/GraphicsResource.h>
#include <DX3D/Core/Common.h>
#include <DX3D/Core/Base.h>
#include <d3d11.h>
#include <wrl.h>

namespace dx3d {
	class GraphicsDevice : public Base, public std::enable_shared_from_this<GraphicsDevice> {
	public:
		explicit GraphicsDevice(const GraphicsDeviceDesc& desc);
		virtual ~GraphicsDevice() override;

		SwapChainPtr CreateSwapChain(const SwapChainDesc& desc) const;
		DeviceContextPtr CreateDeviceContext();
		ShaderBinaryPtr CompileShader(const ShaderCompileDesc& desc);
		GraphicsPipelineStatePtr CreateGraphicsPipelineState(const GraphicsPipelineStateDesc& desc);

		VertexBufferPtr CreateVertexBuffer(const VertexBufferDesc& desc);

		void ExecuteCommandList(DeviceContext& context);

	private:
		GraphicsResourceDesc GetGraphicsResourceDesc() const noexcept;

	private:
		Microsoft::WRL::ComPtr<ID3D11Device> m_D3dDevice{};
		Microsoft::WRL::ComPtr<ID3D11DeviceContext> m_D3dContext{};
		Microsoft::WRL::ComPtr<IDXGIDevice> m_DxgiDevice{};
		Microsoft::WRL::ComPtr<IDXGIAdapter> m_DxgiAdapter{};
		Microsoft::WRL::ComPtr<IDXGIFactory> m_DxgiFactory{};
	};
}