#pragma once

#include "RE/B/BSShadowLight.hpp"
#include "RE/N/NiCamera.hpp"

namespace RE
{
	class BSGeometryListCullingProcess;

	class __declspec(novtable) BSShadowDirectionalLight : public BSShadowLight
	{
	public:
		inline static constexpr const auto& RTTI = RTTI::BSShadowDirectionalLight;
		inline static constexpr const auto& VTABLE = VTABLE::BSShadowDirectionalLight;

		struct FitBounds
		{
			NiPoint3 minimum;
			NiPoint3 maximum;
		};
		static_assert(sizeof(FitBounds) == 0x18);
		static_assert(offsetof(FitBounds, maximum) == 0xC);

		// members
		NiPoint3                      acceptedDirection;     // 0x200
		std::byte                     unk20C[0x4];           // 0x20C
		NiPoint3                      priorDirection;        // 0x210
		std::byte                     unk21C[0x4];           // 0x21C
		float                         interpolationProgress; // 0x220
		std::byte                     unk224[0x2C];          // 0x224
		float                         splitDistances[4];     // 0x250
		FitBounds                     fitBounds[4];          // 0x260
		NiPointer<NiCamera>           shadowCamera;          // 0x2C0
		BSGeometryListCullingProcess* cullingProcess;        // 0x2C8
		std::byte                     unk2D0[0x10];          // 0x2D0
	};

	static_assert(sizeof(BSShadowDirectionalLight) == 0x2E0);
	static_assert(offsetof(BSShadowDirectionalLight, shadowMapCount) == 0x190);
	static_assert(offsetof(BSShadowDirectionalLight, shadowMapData) == 0x198);
	static_assert(offsetof(BSShadowDirectionalLight, acceptedDirection) == 0x200);
	static_assert(offsetof(BSShadowDirectionalLight, priorDirection) == 0x210);
	static_assert(offsetof(BSShadowDirectionalLight, interpolationProgress) == 0x220);
	static_assert(offsetof(BSShadowDirectionalLight, splitDistances) == 0x250);
	static_assert(offsetof(BSShadowDirectionalLight, fitBounds) == 0x260);
	static_assert(offsetof(BSShadowDirectionalLight, shadowCamera) == 0x2C0);
	static_assert(offsetof(BSShadowDirectionalLight, cullingProcess) == 0x2C8);
}
