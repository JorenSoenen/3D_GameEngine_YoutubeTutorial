#include <DX3D/Graphics/GraphicsEngine.h>
#include <DX3D/Graphics/GraphicsDevice.h>
#include <DX3D/Graphics/DeviceContext.h>
#include <DX3D/Graphics/SwapChain.h>
using namespace dx3d;

dx3d::GraphicsEngine::GraphicsEngine(const GraphicsEngineDesc desc)
	: Base(desc.base)
{
	m_graphicsDevice = std::make_shared<GraphicsDevice>(GraphicsDeviceDesc{m_Logger});

	auto& device = *m_graphicsDevice;
	m_DeviceContext = device.CreateDeviceContext();

	constexpr char shaderSourceCode[] =
		R"(
void VSMain()
{
}
void PSMain()
{
}
)";
	constexpr char shaderSourceName[] = "Basic";
	constexpr auto shaderSourceCodeSize = std::size(shaderSourceCode);

	auto vs  = device.CompileShader({shaderSourceName, shaderSourceCode, shaderSourceCodeSize,
		"VSMain", ShaderType::VertexShader});

	auto ps  = device.CompileShader({shaderSourceName, shaderSourceCode, shaderSourceCodeSize,
		"VSMain", ShaderType::PixelShader});

	m_Pipeline = device.CreateGraphicsPipelineState({ *vs, *ps });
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

	auto& device = *m_graphicsDevice;
	device.ExecuteCommandList(context);
	swapChain.Present();
}
