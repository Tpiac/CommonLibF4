#pragma once

#include <cstdint>

namespace RE::BSGraphics
{
	// Logical IDs; pooled targets must be acquired before a platform lookup.
	enum class RenderTargetID : std::int32_t
	{
		kFrameBuffer = 0,
		kMain = 1,
		kMainCopy = 2,
		kSSRPrepass = 4,
		kSSR = 5,
		kSSRBlurred0 = 6,
		kSSRBlurred1 = 7,
		kSSRDepth = 8,
		kRefractionNormals = 14,
		kMenuBackground = 15,
		kGBufferAlbedoSpecular = 26,
		kGBufferNormal = 27,
		kGBufferEnvironment = 29,
		kGBufferAmbient = 30,
		kGBufferEmissive = 31,
		kGBufferMotionVectors = 32,
		kDiffuseLight = 33,
		kDiffuseSpecular = 34,
		kDiffuseLightTiled = 35,
		kDiffuseSpecularTiled = 36,
		kAmbientOcclusion = 37,
		kAmbientOcclusionHalf = 39,
		kSAOCameraZ = 40,
		kPipboy = 60,
		kPipboySwap = 61,
		kRainOcclusion = 86,
		kCount = 100
	};

	static_assert(static_cast<std::int32_t>(RenderTargetID::kFrameBuffer) == 0);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kMain) == 1);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kMainCopy) == 2);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kSSRPrepass) == 4);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kSSR) == 5);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kSSRBlurred0) == 6);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kSSRBlurred1) == 7);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kSSRDepth) == 8);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kRefractionNormals) == 14);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kMenuBackground) == 15);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kGBufferAlbedoSpecular) == 26);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kGBufferNormal) == 27);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kGBufferEnvironment) == 29);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kGBufferAmbient) == 30);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kGBufferEmissive) == 31);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kGBufferMotionVectors) == 32);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kDiffuseLight) == 33);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kDiffuseSpecular) == 34);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kDiffuseLightTiled) == 35);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kDiffuseSpecularTiled) == 36);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kAmbientOcclusion) == 37);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kAmbientOcclusionHalf) == 39);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kSAOCameraZ) == 40);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kPipboy) == 60);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kPipboySwap) == 61);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kRainOcclusion) == 86);
	static_assert(static_cast<std::int32_t>(RenderTargetID::kCount) == 100);

	enum class DepthStencilTargetID : std::int32_t
	{
		kMain = 1,
		kRainOcclusion = 8,
		kCount = 12
	};

	static_assert(static_cast<std::int32_t>(DepthStencilTargetID::kMain) == 1);
	static_assert(static_cast<std::int32_t>(DepthStencilTargetID::kRainOcclusion) == 8);
	static_assert(static_cast<std::int32_t>(DepthStencilTargetID::kCount) == 12);

	enum class ShaderFlags : std::uint32_t
	{
		DIRTY_RENDERTARGET = 0x1,
		DIRTY_VIEWPORT = 0x2,
		DIRTY_DEPTH_STENCIL_STATE = 0x4,
		DIRTY_RASTERIZER_STATE = 0x8,
		DIRTY_BLEND_STATE = 0x10,
		DIRTY_INPUT_LAYOUT = 0x20,
		DIRTY_PRIMITIVE_TOPOLOGY = 0x40
	};

	static_assert(static_cast<std::uint32_t>(ShaderFlags::DIRTY_RENDERTARGET) == 0x1);
	static_assert(static_cast<std::uint32_t>(ShaderFlags::DIRTY_VIEWPORT) == 0x2);
	static_assert(static_cast<std::uint32_t>(ShaderFlags::DIRTY_DEPTH_STENCIL_STATE) == 0x4);
	static_assert(static_cast<std::uint32_t>(ShaderFlags::DIRTY_RASTERIZER_STATE) == 0x8);
	static_assert(static_cast<std::uint32_t>(ShaderFlags::DIRTY_BLEND_STATE) == 0x10);
	static_assert(static_cast<std::uint32_t>(ShaderFlags::DIRTY_INPUT_LAYOUT) == 0x20);
	static_assert(static_cast<std::uint32_t>(ShaderFlags::DIRTY_PRIMITIVE_TOPOLOGY) == 0x40);
}
