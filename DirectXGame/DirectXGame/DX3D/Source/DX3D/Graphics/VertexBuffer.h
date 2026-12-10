#pragma once
#include <DX3D/Graphics/GraphicsResource.h>
namespace dx3d {
	class VertexBuffer final : public GraphicsResource {
	public:
		VertexBuffer(const VertexBufferDesc& desc,const GraphicsResourceDesc& gDesc);
		ui32 GetVertexListSize() const noexcept;

	private:
		Microsoft::WRL::ComPtr<ID3D11Buffer> m_Buffer{};
		ui32 m_VertexSize{};
		ui32 m_VertexListSize{};

		friend class DeviceContext;
	};
}