#pragma once

#include "RE/B/BSShadowLight.hpp"

namespace RE
{
	class __declspec(novtable) BSShadowParabolicLight : public BSShadowLight
	{
	public:
		inline static constexpr const auto& RTTI = RTTI::BSShadowParabolicLight;
		inline static constexpr const auto& VTABLE = VTABLE::BSShadowParabolicLight;
	};

	static_assert(sizeof(BSShadowParabolicLight) == 0x200);
	static_assert(offsetof(BSShadowParabolicLight, shadowMapCount) == 0x190);
	static_assert(offsetof(BSShadowParabolicLight, shadowMapData) == 0x198);
}
