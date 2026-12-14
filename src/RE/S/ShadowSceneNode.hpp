#pragma once

#include "RE/N/NiNode.hpp"

namespace RE
{
	class BSShadowDirectionalLight;

	class __declspec(novtable) ShadowSceneNode : public NiNode
	{
	public:
		inline static constexpr const auto& RTTI = RTTI::ShadowSceneNode;
		inline static constexpr const auto& VTABLE = VTABLE::ShadowSceneNode;
		inline static constexpr const auto& NI_RTTI = Ni_RTTI::ShadowSceneNode;

		// members
		std::byte unk140[0xC8];							   // 0x140
		BSShadowDirectionalLight* directionalShadowLight; // 0x208
	};

	static_assert(offsetof(ShadowSceneNode, directionalShadowLight) == 0x208);
}
