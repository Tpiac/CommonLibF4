#pragma once

#include "RE/B/BSShader.hpp"

namespace RE
{
	class BSRenderPass;

	class __declspec(novtable) BSUtilityShader : public BSShader // 0x000
	{
	public:
		inline static constexpr const auto& RTTI = RTTI::BSUtilityShader;
		inline static constexpr const auto& VTABLE = VTABLE::BSUtilityShader;

		// Technique bits, named from BSUtilityShaderMacros::Get.
		enum class Flags : std::uint32_t
		{
			VertexColors = 1u << 0,
			Texture = 1u << 1,
			Skinned = 1u << 2,
			Normals = 1u << 3,
			BinormalTangent = 1u << 4,
			Landscape = 1u << 5,
			Eye = 1u << 6,
			AlphaTest = 1u << 7,
			ClipVolume = 1u << 8,
			RenderNormal = 1u << 9,
			RenderNormalFalloff = 1u << 10,
			RenderNormalClamp = 1u << 11,
			RenderNormalClear = 1u << 12,
			RenderDepth = 1u << 13,
			RenderShadowMap = 1u << 14,
			RenderShadowMapClamped = 1u << 15,
			RenderShadowMapPB = 1u << 16,
			DebugShadowSplit = 1u << 18,
			GrayscaleMask = 1u << 20,
			Combined = 1u << 21,
			Instanced = 1u << 23,
			VatsMask = 1u << 24,
			RenderBaseTexture = 1u << 25,
			TreeAnim = 1u << 26,
			LodObject = 1u << 27,
			AdditionalAlphaMask = 1u << 28,
			Spline = 1u << 30
		};

		auto SetupTechnique(std::uint32_t a_currentPass) -> bool override
		{
			using FuncType = decltype(&BSUtilityShader::SetupTechnique);
			static const auto FUNC = REL::Relocation<FuncType>(ID::BSUtilityShader::SetupTechnique);
			return std::invoke(FUNC, this, a_currentPass);
		}

		[[nodiscard]]
		static auto GetSingleton() -> BSUtilityShader*&
		{
			static const auto SINGLETON = REL::Relocation<BSUtilityShader**>(ID::BSUtilityShader::Singleton);
			return *SINGLETON;
		}

		auto CreateCommandBuffer(BSRenderPass* a_pass) -> std::byte*
		{
			using FuncType = decltype(&BSUtilityShader::CreateCommandBuffer);
			static const auto FUNC = REL::Relocation<FuncType>(ID::BSUtilityShader::CreateCommandBuffer);
			return std::invoke(FUNC, this, a_pass);
		}

		// members
		std::uint32_t currentTechniqueID; // 0x118
		std::uint32_t currentDecl;		  // 0x11C
	};

	static_assert(sizeof(BSUtilityShader) == 0x120);
}
