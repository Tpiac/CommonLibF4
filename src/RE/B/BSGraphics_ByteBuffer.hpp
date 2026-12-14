#pragma once

#include "RE/B/BSGraphics_Buffer.hpp"

namespace RE::BSGraphics
{
	class ByteBuffer : public Buffer
	{
	public:
	};
	static_assert(sizeof(ByteBuffer) == 0x50);
}
