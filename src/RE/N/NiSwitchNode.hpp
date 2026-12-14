#pragma once

#include "RE/N/NiNode.hpp"
#include "RE/N/NiTArray.hpp"

namespace RE
{
	class __declspec(novtable) alignas(0x10) NiSwitchNode : public NiNode
	{
	public:
		inline static constexpr const auto& RTTI = RTTI::NiSwitchNode;
		inline static constexpr const auto& VTABLE = VTABLE::NiSwitchNode;
		inline static constexpr const auto& NI_RTTI = Ni_RTTI::NiSwitchNode;

		// The active child, or null for -1 or an index past the children.
		[[nodiscard]]
		auto GetActiveChild() const noexcept -> NiAVObject*
		{
			if (index < 0)
				return nullptr;

			const auto child = static_cast<std::uint32_t>(index);
			if (child >= children.size())
				return nullptr;

			return children[static_cast<decltype(children)::size_type>(child)].get();
		}

		// members
		std::uint16_t switchFlags;					   // 0x140
		std::int32_t index;							   // 0x144
		float savedTime;							   // 0x148
		std::uint32_t revID;						   // 0x14C
		NiTPrimitiveArray<std::uint32_t> childRevIDs; // 0x150
	};

	static_assert(offsetof(NiSwitchNode, index) == 0x144);
	static_assert(offsetof(NiSwitchNode, childRevIDs) == 0x150);
	static_assert(sizeof(NiSwitchNode) == 0x170);
}
