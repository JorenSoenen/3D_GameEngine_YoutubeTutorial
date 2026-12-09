#include <DX3D/Graphics/ShaderBinary.h>
#include <DX3D/Graphics/GraphicsUtils.h>
#include <d3dcompiler.h>

dx3d::ShaderBinary::ShaderBinary(const ShaderCompileDesc& desc, const GraphicsResourceDesc& gDesc)
	: GraphicsResource(gDesc),
	m_Type{ desc.shaderType }
{
	if(!desc.shaderSourceName) DX3DLogThrowInvalidArg("No shader source name provided.");
	if(!desc.shaderSourceCode) DX3DLogThrowInvalidArg("No shader source code provided.");
	if(!desc.shaderSourceCodeSize) DX3DLogThrowInvalidArg("No shader source code size provided.");
	if(!desc.shaderEntryPoint) DX3DLogThrowInvalidArg("No shader entry point provided.");


	UINT compilerFlags{};

#ifdef  _DEBUG
	compilerFlags |= D3DCOMPILE_DEBUG;
#endif //  _DEBUG

	Microsoft::WRL::ComPtr<ID3DBlob> errorBlob{};
	DX3DGraphicsCheckShaderCompile(
		D3DCompile(
			desc.shaderSourceCode,
			desc.shaderSourceCodeSize,
			desc.shaderSourceName,
			nullptr,
			nullptr,
			desc.shaderEntryPoint,
			dx3d::GraphicsUtils::GetShaderModelTarget(desc.shaderType),
			compilerFlags,
			0,
			&m_Blob,
			&errorBlob
		),
		errorBlob.Get()
	);

}

dx3d::ShaderBinaryData dx3d::ShaderBinary::GetData() const noexcept {
	return {
		m_Blob->GetBufferPointer(),
		m_Blob->GetBufferSize()
	};
}

dx3d::ShaderType dx3d::ShaderBinary::GetType() const noexcept {
	return m_Type;
}
