#pragma once

#include "REL/Relocation.hpp"

namespace RE
{
	class BSGeometryListCullingProcess;
}

namespace RE::DrawWorld
{
	// Render_PreUI calls the registered callback first, before any world setup.
	using UpdateWaterFunc = void (*)(BSGeometryListCullingProcess*);

	// Controls whether full effects are used or only gamma-only processing is applied.
	[[nodiscard]] inline bool& GetEndOfFrameImagespaceEffectsEnabled()
	{
		static REL::Relocation<bool*> enabled{ ID::DrawWorld::EndOfFrameImagespaceEffectsEnabled };
		return *enabled;
	}

	inline void SetUpdateWaterFunc(UpdateWaterFunc a_func)
	{
		using FuncType = decltype(&DrawWorld::SetUpdateWaterFunc);
		static const auto FUNC = REL::Relocation<FuncType>(ID::DrawWorld::SetUpdateWaterFunc);
		std::invoke(FUNC, a_func);
	}
}
