#pragma once

#include "REL/Relocation.hpp"

namespace RE::DrawWorld
{
    // Controls whether full effects are used or only gamma-only processing is applied.
	[[nodiscard]] inline bool& GetEndOfFrameImagespaceEffectsEnabled()
	{
		static REL::Relocation<bool*> enabled{ ID::DrawWorld::EndOfFrameImagespaceEffectsEnabled };
		return *enabled;
	}
}