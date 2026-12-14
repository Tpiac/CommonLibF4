#pragma once

#include "RE/B/BSGraphics_TextureHeader.hpp"

#include <cstddef>
#include <cstdint>

namespace RE::BSGraphics
{
	class Texture
	{
	public:
		// members
		REX::W32::ID3D11ShaderResourceView* srView;		 // 0x00
		REX::W32::ID3D11Texture2D* texture;				 // 0x08
		REX::W32::ID3D11UnorderedAccessView* uaView;		 // 0x10
		std::byte pad18[0x10];							 // 0x18
		TextureHeader header;							 // 0x28 - format is the created DXGI format
		std::byte pad30[0xC];							 // 0x30
		std::uint8_t minLOD;							 // 0x3C - streamed mip floor, read by SetTexture
		std::byte pad3D[0x3];							 // 0x3D
	};

	static_assert(sizeof(Texture) == 0x40);
	static_assert(offsetof(Texture, header) == 0x28);
	static_assert(offsetof(Texture, minLOD) == 0x3C);
}
