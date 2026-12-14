#pragma once

#include "RE/B/BSShadowLight.hpp"

namespace RE
{
	class __declspec(novtable) BSShadowFrustumLight : public BSShadowLight
	{
	public:
		inline static constexpr const auto& RTTI = RTTI::BSShadowFrustumLight;
		inline static constexpr const auto& VTABLE = VTABLE::BSShadowFrustumLight;

		// members
		float     nearClip;       // 0x200
		float     farClipOverride; // 0x204
		std::byte unk208[0x8];    // 0x208
	};

	static_assert(sizeof(BSShadowFrustumLight) == 0x210);
	static_assert(offsetof(BSShadowFrustumLight, shadowMapCount) == 0x190);
	static_assert(offsetof(BSShadowFrustumLight, shadowMapData) == 0x198);
	static_assert(offsetof(BSShadowFrustumLight, nearClip) == 0x200);
	static_assert(offsetof(BSShadowFrustumLight, farClipOverride) == 0x204);
}
