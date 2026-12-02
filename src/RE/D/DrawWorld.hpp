#pragma once

namespace RE::DrawWorld
{
    // Controls whether full effects are used or only gamma-only processing is applied.
	[[nodiscard]] inline bool& GetEndOfFrameImagespaceEffectsEnabled()
	{
		static bool enabled = false;
		return enabled;
	}
}