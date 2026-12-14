#pragma once

#include "RE/N/NiPointer.hpp"

namespace RE
{
	class BSGeometry;
	class BSInstanceGroupPass;
	class BSLight;
	class BSShader;
	class BSShaderProperty;

	namespace NVFlex
	{
		class DebrisInstanceGroupPass;
	}

	class BSRenderPass
	{
	private:
		BSRenderPass() = delete;
		BSRenderPass(const BSRenderPass&) = delete;
		BSRenderPass(BSRenderPass&&) = delete;
		~BSRenderPass() = delete;

		auto operator=(const BSRenderPass&) -> BSRenderPass& = delete;
		auto operator=(BSRenderPass&&) -> BSRenderPass& = delete;

	public:
		[[nodiscard]] auto GetShaderProperty() noexcept -> BSShaderProperty* { return shaderProperty; }
		[[nodiscard]] auto GetShaderProperty() const noexcept -> const BSShaderProperty* { return shaderProperty; }

		[[nodiscard]] auto GetGeometry() noexcept -> BSGeometry* { return geometry; }
		[[nodiscard]] auto GetGeometry() const noexcept -> const BSGeometry* { return geometry; }

		// members
		std::byte*                                 commandBuffer;            // 0x00
		BSShader*                                  shader;                   // 0x08
		BSShaderProperty*                          shaderProperty;           // 0x10
		BSGeometry*                                geometry;                 // 0x18
		BSInstanceGroupPass*                       instanceGroupPass;        // 0x20
		NiPointer<NVFlex::DebrisInstanceGroupPass> debrisInstanceGroupPass;  // 0x28
		BSLight**                                  sceneLights;              // 0x30
		BSRenderPass*         propertyNext;             // 0x38, property ownership chain
		BSRenderPass*         batchNext;                // 0x40, batch/persistent replay chain
		std::uint32_t         passEnum;                  // 0x48
		std::uint8_t          passType;                  // 0x4C
		std::uint8_t          unk4D;                     // 0x4D
		std::int8_t           lodMode;                   // 0x4E
		std::uint8_t          unk4F;                     // 0x4F
		std::uint8_t          numLights;                 // 0x50
		std::byte             unk51[7];                 // 0x51, unknown storage, not padding
	};

	static_assert(offsetof(BSRenderPass, sceneLights) == 0x30);
	static_assert(offsetof(BSRenderPass, passEnum) == 0x48);
	static_assert(offsetof(BSRenderPass, unk4D) == 0x4D);
	static_assert(offsetof(BSRenderPass, lodMode) == 0x4E);
	static_assert(offsetof(BSRenderPass, unk4F) == 0x4F);
	static_assert(offsetof(BSRenderPass, numLights) == 0x50);
	static_assert(offsetof(BSRenderPass, unk51) == 0x51);
	static_assert(sizeof(BSRenderPass) == 0x58);
}
