#pragma once
#include <DX3D/Graphics/GraphicsResource.h>

namespace dx3d {
	class GraphicsPipelineState final : public GraphicsResource {
	public:
		GraphicsPipelineState(const GraphicsPipelineStateDesc& desc, const GraphicsResourceDesc& gDesc);

	private:
		Microsoft::WRL::ComPtr<ID3D11VertexShader> m_Vs{};
		Microsoft::WRL::ComPtr<ID3D11PixelShader> m_Ps{};

		friend class DeviceContext;
	};
}