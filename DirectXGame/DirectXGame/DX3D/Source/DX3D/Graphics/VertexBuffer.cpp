#include <DX3D/Graphics/VertexBuffer.h>

dx3d::VertexBuffer::VertexBuffer(const VertexBufferDesc& desc, const GraphicsResourceDesc& gDesc)
	: GraphicsResource(gDesc),
	m_VertexSize{ desc.vertexSize },
	m_VertexListSize{ desc.vertexListSize }
{
	if (!desc.vertexList) DX3DLogThrowInvalidArg("No vertex list provided.");
	if (!desc.vertexListSize) DX3DLogThrowInvalidArg("Vertex list size must be non-zero.");
	if (!desc.vertexSize) DX3DLogThrowInvalidArg("Vertex size must be non-zero.");

	D3D11_BUFFER_DESC buffDesc{};
	buffDesc.ByteWidth = desc.vertexListSize * desc.vertexSize;
	buffDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

	D3D11_SUBRESOURCE_DATA initData{};
	initData.pSysMem = desc.vertexList;

	DX3DGraphicsLogThrowOnFail(
		m_Device.CreateBuffer(&buffDesc, &initData, &m_Buffer),
		"CreateBuffer failed."
	);
}

dx3d::ui32 dx3d::VertexBuffer::GetVertexListSize() const noexcept {
	return m_VertexListSize;
}
