#pragma once

#include "RE/B/BSTriShape.hpp"

namespace RE
{
	class __declspec(novtable) BSMeshLODTriShape : public BSTriShape
	{
	public:
		inline static constexpr const auto& RTTI = RTTI::BSMeshLODTriShape;
		inline static constexpr const auto& VTABLE = VTABLE::BSMeshLODTriShape;
		inline static constexpr const auto& NI_RTTI = Ni_RTTI::BSMeshLODTriShape;

		// members
		std::uint32_t lodTriangleCounts[3]; // 0x170
		std::uint32_t pad17C;			   // 0x17C
	};

	static_assert(offsetof(BSMeshLODTriShape, lodTriangleCounts) == 0x170);
	static_assert(sizeof(BSMeshLODTriShape) == 0x180);
}
