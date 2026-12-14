#pragma once

#include "RE/B/BSIntrusiveRefCounted.hpp"
#include "RE/N/NiPointer.hpp"
#include "RE/N/NiTexture.hpp"

namespace RE
{
	class BSEffectShaderData : public BSIntrusiveRefCounted // 0x00
	{
	public:
		// members
		std::byte unk04[0xC];			   // 0x04
		NiPointer<NiTexture> shaderTexture;  // 0x10
		NiPointer<NiTexture> paletteTexture; // 0x18
		NiPointer<NiTexture> blockOutTexture; // 0x20
		std::byte unk28[0x60];			   // 0x28
	};

	static_assert(offsetof(BSEffectShaderData, shaderTexture) == 0x10);
	static_assert(offsetof(BSEffectShaderData, blockOutTexture) == 0x20);
	static_assert(sizeof(BSEffectShaderData) == 0x88);
}
