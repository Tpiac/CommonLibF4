#pragma once

#include "RE/B/BSGraphics_ByteBuffer.hpp"
#include "RE/B/BSGraphics_StructuredBuffer.hpp"
#include "RE/B/BSTriShape.hpp"

namespace RE
{
	class __declspec(novtable) BSMergeInstancedTriShape : public BSTriShape
	{
	public:
		inline static constexpr const auto& RTTI = RTTI::BSMergeInstancedTriShape;
		inline static constexpr const auto& VTABLE = VTABLE::BSMergeInstancedTriShape;
		inline static constexpr const auto& NI_RTTI = Ni_RTTI::BSMergeInstancedTriShape;

		// members
		BSGraphics::StructuredBuffer* shapeDataBuffer;		// 0x170, 80-byte instance records
		BSGraphics::ByteBuffer* shapeIdLookupTable;		// 0x178, u16 slot to record index
		std::uint32_t vsAttributeOffsets[4];				// 0x180
		std::uint32_t vertexStride;						// 0x190
		std::uint32_t trianglesPerSlot;					// 0x194
		std::uint32_t startIndexSlot;					// 0x198, engine rewrites it per LOD mode
		std::uint32_t pad19C;							// 0x19C
		std::uint32_t lodTriangleCounts[4];				// 0x1A0
	};

	static_assert(offsetof(BSMergeInstancedTriShape, shapeDataBuffer) == 0x170);
	static_assert(offsetof(BSMergeInstancedTriShape, vertexStride) == 0x190);
	static_assert(offsetof(BSMergeInstancedTriShape, lodTriangleCounts) == 0x1A0);
	static_assert(sizeof(BSMergeInstancedTriShape) == 0x1B0);
}
