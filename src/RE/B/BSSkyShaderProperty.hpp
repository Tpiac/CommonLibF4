#pragma once

#include "RE/B/BSShaderProperty.hpp"
#include "RE/N/NiColorA.hpp"
#include "RE/N/NiPointer.hpp"
#include "RE/N/NiTexture.hpp"

namespace RE
{
	class __declspec(novtable) BSSkyShaderProperty : public BSShaderProperty
	{
	public:
		inline static constexpr const auto& RTTI = RTTI::BSSkyShaderProperty;
		inline static constexpr const auto& VTABLE = VTABLE::BSSkyShaderProperty;
		inline static constexpr const auto& NI_RTTI = Ni_RTTI::BSSkyShaderProperty;

		enum class SkyObject : std::uint32_t
		{
			kSun = 0x0,
			kSunGlare = 0x1,
			kAtmosphere = 0x2,
			kClouds = 0x3,
			kSkyQuad = 0x4,
			kStars = 0x5,
			kMoon = 0x6,
			kMoonShadow = 0x7
		};

		// members
		NiColorA             kBlendColor;           // 0x70 - alpha is the object's fade
		NiPointer<NiTexture> textures[3];           // 0x80
		std::uint8_t         pad98[0x08];           // 0x98
		float                fadeValue;             // 0xA0
		std::uint16_t        starsIndex;            // 0xA4
		bool                 isFirstTextureSpecial; // 0xA6
		REX::Enum<SkyObject> skyObjectType;         // 0xA8
	};

	static_assert(offsetof(BSSkyShaderProperty, kBlendColor) == 0x70);
	static_assert(offsetof(BSSkyShaderProperty, skyObjectType) == 0xA8);
	static_assert(sizeof(BSSkyShaderProperty) == 0xB0);
}
