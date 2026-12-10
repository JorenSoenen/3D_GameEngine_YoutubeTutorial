#include <DX3D/Graphics/GraphicsEngine.h>
#include <DX3D/Graphics/GraphicsDevice.h>
#include <DX3D/Graphics/DeviceContext.h>
#include <DX3D/Graphics/SwapChain.h>
#include <DX3D/Math/Vec3.h>
#include <DX3D/Graphics/VertexBuffer.h>
using namespace dx3d;

dx3d::GraphicsEngine::GraphicsEngine(const GraphicsEngineDesc desc)
	: Base(desc.base)
{
	m_graphicsDevice = std::make_shared<GraphicsDevice>(GraphicsDeviceDesc{m_Logger});

	auto& device = *m_graphicsDevice;
	m_DeviceContext = device.CreateDeviceContext();

	constexpr char shaderSourceCode[] =
		R"(
float4 VSMain(float3 pos: POSITION): SV_Position
{
return float4(pos.xyz, 1.0);
}
float4 PSMain(): SV_Target
{
return float4(1.0,1.0,1.0,1.0);
}
)";

	constexpr char shaderSourceName[] = "Basic";
	constexpr auto shaderSourceCodeSize = std::size(shaderSourceCode);

	auto vs  = device.CompileShader({shaderSourceName, shaderSourceCode, shaderSourceCodeSize,
		"VSMain", ShaderType::VertexShader});

	auto ps  = device.CompileShader({shaderSourceName, shaderSourceCode, shaderSourceCodeSize,
		"PSMain", ShaderType::PixelShader});

	m_Pipeline = device.CreateGraphicsPipelineState({ *vs, *ps });

	const Vec3 vertexList[] = {
		{-0.5f, -0.5f, 0.0f},
		{0.0f, 0.5f, 0.0f},
		{0.5f, -0.5f, 0.0f}
	};
	m_VB = device.CreateVertexBuffer({ vertexList , std::size(vertexList), sizeof(Vec3) });
}

dx3d::GraphicsEngine::~GraphicsEngine()
{}

GraphicsDevice& dx3d::GraphicsEngine::GetGraphicsDevice() noexcept {
	return *m_graphicsDevice;
}

void dx3d::GraphicsEngine::Render(SwapChain& swapChain) {
	auto& context = *m_DeviceContext;
	context.ClearAndSetBackBuffer(swapChain, { 1,0,0,1 });
	context.SetGraphicsPipelineState(*m_Pipeline);

	context.SetViewportSize(swapChain.GetSize());

	auto& vb = *m_VB;
	context.SetVertexBuffer(vb);
	context.DrawTriangleList(vb.GetVertexListSize(), 0u);

	auto& device = *m_graphicsDevice;
	device.ExecuteCommandList(context);
	swapChain.Present();
}
