#pragma once

#include "RE/B/BSFixedString.hpp"
#include "RE/B/BSResource_Stream.hpp"
#include "RE/B/BSTSmartPointer.hpp"

namespace RE
{
	class __declspec(novtable) BSIStream
	{
	public:
		inline static constexpr const auto& RTTI = RTTI::BSIStream;
		inline static constexpr const auto& VTABLE = VTABLE::BSIStream;

		virtual ~BSIStream(); // 0x00

		[[nodiscard]] auto IsGood() const noexcept -> bool { return good; }

		// members
		BSTSmartPointer<BSResource::Stream> stream; // 0x08
		bool                                good;   // 0x10
		BSFixedString                       name;   // 0x18
	};

	static_assert(offsetof(BSIStream, stream) == 0x08);
	static_assert(offsetof(BSIStream, good) == 0x10);
	static_assert(offsetof(BSIStream, name) == 0x18);
	static_assert(sizeof(BSIStream) == 0x20);
}
