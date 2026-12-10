#include <DX3D/Graphics/DeviceContext.h>
#include <DX3D/Graphics/SwapChain.h>
#include <DX3D/Graphics/GraphicsPipelineState.h>
#include <DX3D/Graphics/VertexBuffer.h>

dx3d::DeviceContext::DeviceContext(const GraphicsResourceDesc& gDesc)
	: GraphicsResource(gDesc)
{
	DX3DGraphicsLogThrowOnFail(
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

void dx3d::DeviceContext::SetGraphicsPipelineState(const GraphicsPipelineState& pipeline) {
	m_Context->IASetInputLayout(pipeline.m_Layout.Get());
	m_Context->VSSetShader(pipeline.m_Vs.Get(), nullptr, 0);
	m_Context->PSSetShader(pipeline.m_Ps.Get(), nullptr, 0);
}

void dx3d::DeviceContext::SetVertexBuffer(const VertexBuffer& buffer) {
	auto buf = buffer.m_Buffer.Get();
	auto stride = buffer.m_VertexSize;
	auto offset = 0u;
	m_Context->IASetVertexBuffers(0, 1, &buf, &stride, &offset);
}

void dx3d::DeviceContext::SetViewportSize(const Rect& size) {
	D3D11_VIEWPORT vp{};
	vp.Width = static_cast<f32>(size.width);
	vp.Height = static_cast<f32>(size.height);
	vp.MinDepth = 0.0f;
	vp.MaxDepth = 1.0f;

	m_Context->RSSetViewports(1, &vp);
}

void dx3d::DeviceContext::DrawTriangleList(ui32 vertexCount, ui32 startVertexLocation) {
	m_Context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	m_Context->Draw(vertexCount, startVertexLocation);
}