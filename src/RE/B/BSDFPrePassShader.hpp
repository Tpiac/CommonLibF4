#pragma once

#include "RE/B/BSShader.hpp"

namespace RE
{
	class __declspec(novtable) BSDFPrePassShader : public BSShader
	{
	public:
		inline static constexpr const auto& RTTI = RTTI::BSDFPrePassShader;
		inline static constexpr const auto& VTABLE = VTABLE::BSDFPrePassShader;

		// clears the NORMALS, BINORMAL_TANGENT and CHARACTER_LIGHT_MASK bits of the technique
		static constexpr std::uint32_t PIXEL_SHADER_ID_MASK{ 0xFFFFEFE7 };

		[[nodiscard]] static constexpr auto GetPixelShaderID(std::uint32_t a_technique) noexcept -> std::uint32_t
		{
			return a_technique & PIXEL_SHADER_ID_MASK;
		}
	};
}
