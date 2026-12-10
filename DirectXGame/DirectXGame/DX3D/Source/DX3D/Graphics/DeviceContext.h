#pragma once
#include <DX3D/Graphics/GraphicsResource.h>
#include <DX3D/Math/Vec4.h>

namespace dx3d {
	class DeviceContext final : public GraphicsResource {
	public:
		explicit DeviceContext(const GraphicsResourceDesc& gDesc);
		void ClearAndSetBackBuffer(const SwapChain& swapChain, const Vec4& color);
		void SetGraphicsPipelineState(const GraphicsPipelineState& pipeline);
		void SetVertexBuffer(const VertexBuffer& buffer);
		void SetViewportSize(const Rect& size);
		void DrawTriangleList(ui32 vertexCount, ui32 startVertexLocation);

	private:
		Microsoft::WRL::ComPtr<ID3D11DeviceContext> m_Context{};
		
		friend class GraphicsDevice;
	};
}


