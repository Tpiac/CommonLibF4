#pragma once

#include "RE/B/BSTAtomicValue.hpp"

namespace RE
{
	class BSEventFlag;
}

namespace RE::BSGraphics
{
	class StructuredBuffer
	{
	public:
		// members
		REX::W32::ID3D11Buffer* buffer;						  // 0x00
		REX::W32::ID3D11ShaderResourceView* shaderResource;  // 0x08
		REX::W32::ID3D11UnorderedAccessView* unorderedAccess; // 0x10
		REX::W32::ID3D11Buffer* staging;						  // 0x18
		std::byte pad20[0x8];								  // 0x20
		BSEventFlag* requestEventToWait;						  // 0x28
		BSTAtomicValue<std::uint32_t> pendingRequests;		  // 0x30
		std::uint32_t elementCount;							  // 0x34
		std::uint32_t refCount;								  // 0x38
		std::uint32_t pad3C;								  // 0x3C
	};

	static_assert(sizeof(StructuredBuffer) == 0x40);
	static_assert(offsetof(StructuredBuffer, pendingRequests) == 0x30);
}
