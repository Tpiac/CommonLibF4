#pragma once

#include "RE/B/BSReloadShaderI.hpp"
#include "RE/B/BSShaderTechniqueIDMap.hpp"
#include "RE/N/NiRefObject.hpp"

namespace RE::BSGraphics
{
	class ComputeShader;
}

namespace RE
{
	class __declspec(novtable) BSComputeShader :
		public NiRefObject,    // 0x00
		public BSReloadShaderI // 0x10
	{
	public:
		inline static constexpr const auto& RTTI = RTTI::BSComputeShader;
		inline static constexpr const auto& VTABLE = VTABLE::BSComputeShader;

		// members
		const char*                                                       name;            // 0x18
		BSShaderTechniqueIDMap::MapType<BSGraphics::ComputeShader*>        computeShaders;  // 0x20
	};
}
