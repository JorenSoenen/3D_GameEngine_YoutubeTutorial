#pragma once
#include <DX3D/Graphics/GraphicsResource.h>
namespace dx3d {
	class ShaderBinary final : public GraphicsResource {
	public:
		ShaderBinary(const ShaderCompileDesc& desc, const GraphicsResourceDesc& gDesc);
		ShaderBinaryData GetData() const noexcept;
		ShaderType GetType() const noexcept;

	private:
		Microsoft::WRL::ComPtr<ID3DBlob> m_Blob{};
		ShaderType m_Type{};
	};
}