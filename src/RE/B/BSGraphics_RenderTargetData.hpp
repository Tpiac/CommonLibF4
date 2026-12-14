#pragma once

#include "F4SE/Runtimes.hpp"
#include "RE/B/BSGraphics_CubeMapRenderTargetProperties.hpp"
#include "RE/B/BSGraphics_DepthStencilTargetProperties.hpp"
#include "RE/B/BSGraphics_RenderTargetID.hpp"
#include "RE/B/BSGraphics_RenderTargetProperties.hpp"
#include "RE/B/BSTAtomicValue.hpp"

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>

namespace RE::BSGraphics
{
	namespace Impl
	{
		template <class T>
		[[nodiscard]] auto RuntimeField(void* a_object, std::size_t a_offset) noexcept -> T&
		{
			return *reinterpret_cast<T*>(static_cast<std::byte*>(a_object) + a_offset);
		}

		template <class T>
		[[nodiscard]] auto RuntimeField(const void* a_object, std::size_t a_offset) noexcept -> const T&
		{
			return *reinterpret_cast<const T*>(static_cast<const std::byte*>(a_object) + a_offset);
		}
	}

	class RenderTargetManager
	{
	public:
		using CreateType = void (*)();

		[[nodiscard]]
		static auto GetSingleton() noexcept -> RenderTargetManager*
		{
			static const auto SINGLETON =
				REL::Relocation<RenderTargetManager*>{ ID::BSGraphics::RenderTargetManager::Singleton };
			return SINGLETON.get();
		}

		void SetEnableDynamicResolution(bool a_enableDynamicResolution)
		{
			using FuncType = decltype(&RenderTargetManager::SetEnableDynamicResolution);
			static const auto FUNC =
				REL::Relocation<FuncType>{ ID::BSGraphics::RenderTargetManager::SetEnableDynamicResolution };
			std::invoke(FUNC, this, a_enableDynamicResolution);
		}

		static void SetCurrentViewportForceToRenderTargetDimensions()
		{
			using FuncType = decltype(&RenderTargetManager::SetCurrentViewportForceToRenderTargetDimensions);
			static const auto FUNC =
				REL::Relocation<FuncType>{ ID::BSGraphics::RenderTargetManager::SetCurrentViewportForceToRenderTargetDimensions };
			std::invoke(FUNC);
		}

		void SetUseDynamicResolutionViewportAsDefaultViewport(bool a_useDynamicResolutionViewport)
		{
			using FuncType = decltype(&RenderTargetManager::SetUseDynamicResolutionViewportAsDefaultViewport);
			static const auto FUNC =
				REL::Relocation<FuncType>{ ID::BSGraphics::RenderTargetManager::SetUseDynamicResolutionViewportAsDefaultViewport };
			std::invoke(FUNC, this, a_useDynamicResolutionViewport);
		}

		[[nodiscard]]
		auto GetDynamicWidthRatio() const noexcept -> REX::Float32
		{
			return GetRuntimeField<REX::Float32>(GetDynamicResolutionOffsets().widthRatio);
		}

		[[nodiscard]]
		auto GetDynamicHeightRatio() const noexcept -> REX::Float32
		{
			return GetRuntimeField<REX::Float32>(GetDynamicResolutionOffsets().heightRatio);
		}

		[[nodiscard]]
		auto IsDynamicResolutionCurrentlyActivated() const noexcept -> bool
		{
			return GetRuntimeField<bool>(GetDynamicResolutionOffsets().isActivated);
		}

		[[nodiscard]]
		auto IsUsingDynamicResolutionViewportAsDefaultViewport() const noexcept -> bool
		{
			return GetRuntimeField<bool>(GetDynamicResolutionOffsets().viewportAsDefault);
		}

		void SetDynamicResolutionState(REX::Float32 a_widthRatio, REX::Float32 a_heightRatio, bool a_activated) noexcept
		{
			const auto offsets = GetDynamicResolutionOffsets();
			GetRuntimeField<REX::Float32>(offsets.widthRatio) = a_widthRatio;
			GetRuntimeField<REX::Float32>(offsets.heightRatio) = a_heightRatio;
			GetRuntimeField<bool>(offsets.isActivated) = a_activated;
		}

		[[nodiscard]]
		auto GetRenderTargetPlatformID(std::size_t a_logicalID) noexcept -> std::uint32_t&
		{
			assert(a_logicalID < static_cast<std::size_t>(RenderTargetID::kCount));
			return GetRuntimeField<std::uint32_t>(
				GetRenderTargetOffsets().renderTargetID + (sizeof(std::uint32_t) * a_logicalID));
		}

		[[nodiscard]]
		auto GetRenderTargetPlatformID(std::size_t a_logicalID) const noexcept -> const std::uint32_t&
		{
			assert(a_logicalID < static_cast<std::size_t>(RenderTargetID::kCount));
			return GetRuntimeField<std::uint32_t>(
				GetRenderTargetOffsets().renderTargetID + (sizeof(std::uint32_t) * a_logicalID));
		}

		[[nodiscard]]
		auto GetDepthStencilTargetPlatformID(std::size_t a_logicalID) noexcept -> std::uint32_t&
		{
			assert(a_logicalID < static_cast<std::size_t>(DepthStencilTargetID::kCount));
			return GetRuntimeField<std::uint32_t>(
				GetRenderTargetOffsets().depthStencilTargetID + (sizeof(std::uint32_t) * a_logicalID));
		}

		[[nodiscard]]
		auto GetDepthStencilTargetPlatformID(std::size_t a_logicalID) const noexcept -> const std::uint32_t&
		{
			assert(a_logicalID < static_cast<std::size_t>(DepthStencilTargetID::kCount));
			return GetRuntimeField<std::uint32_t>(
				GetRenderTargetOffsets().depthStencilTargetID + (sizeof(std::uint32_t) * a_logicalID));
		}

	private:
		struct RenderTargetOffsets
		{
			std::size_t depthStencilTargetData;
			std::size_t depthStencilTargetStride;
			std::size_t cubeMapRenderTargetData;
			std::size_t renderTargetID;
			std::size_t depthStencilTargetID;
			std::size_t cubeMapRenderTargetID;
		};

		struct DynamicResolutionOffsets
		{
			std::size_t widthRatio;
			std::size_t heightRatio;
			std::size_t isActivated;
			std::size_t viewportAsDefault;
		};

		[[nodiscard]]
		static auto GetRenderTargetOffsets() noexcept -> RenderTargetOffsets
		{
			constexpr RenderTargetOffsets OG{ 0xC80, 0x18, 0xDA0, 0xDC4, 0xF54, 0xF84 };
			constexpr RenderTargetOffsets NGAE{ 0xC80, 0x1C, 0xDD0, 0xDF4, 0xF84, 0xFB4 };
			return F4SE::IsRuntimeOnlyOG() ? OG : NGAE;
		}

		[[nodiscard]]
		static auto GetDynamicResolutionOffsets() noexcept -> DynamicResolutionOffsets
		{
			constexpr DynamicResolutionOffsets OG{ 0xF88, 0xF8C, 0xFA8, 0xFA7 };
			constexpr DynamicResolutionOffsets NGAE{ 0xFB8, 0xFBC, 0xFE5, 0xFE4 };
			return F4SE::IsRuntimeOnlyOG() ? OG : NGAE;
		}

		template <class T>
		[[nodiscard]]
		auto GetRuntimeField(std::size_t a_offset) noexcept -> T&
		{
			return Impl::RuntimeField<T>(this, a_offset);
		}

		template <class T>
		[[nodiscard]]
		auto GetRuntimeField(std::size_t a_offset) const noexcept -> const T&
		{
			return Impl::RuntimeField<T>(this, a_offset);
		}

	public:
		// members
		std::array<RenderTargetProperties, 100> renderTargetDataArray; // 0x000
	};

	static_assert(offsetof(RenderTargetManager, renderTargetDataArray) == 0x000);

	namespace Impl
	{
		// The tails below are layout models only: they verify the per-runtime offsets the
		// accessors above resolve. The live class carries the members shared by all runtimes.

#define RUNTIME_DATA_CONTENT                                                          \
	std::array<DepthStencilTargetProperties, 12> depthStencilTargetDataArray; /* C80 */ \
	std::array<CubeMapRenderTargetProperties, 1> cubeMapRenderTargetDataArray; /* DA0 */ \
	std::array<std::uint32_t, 100> renderTargetIDs; /* DC4 */                            \
	std::array<std::uint32_t, 12> depthStencilTargetIDs; /* F54 */                       \
	std::array<std::uint32_t, 1> cubeMapRenderTargetIDs; /* F84 */                       \
	REX::Float32 dynamicWidthRatio; /* F88 */                                            \
	REX::Float32 dynamicHeightRatio; /* F8C */                                           \
	REX::Float32 lowestWidthRatio; /* F90 */                                             \
	REX::Float32 lowestHeightRatio; /* F94 */                                            \
	REX::Float32 ratioIncreasePerSeconds; /* F98 */                                      \
	REX::Float32 ratioDecreasePerSeconds; /* F9C */                                      \
	REX::Float32 movementDelta; /* FA0 */                                                \
	bool increaseResolution; /* FA4 */                                                   \
	bool freezeResolution; /* FA5 */                                                     \
	bool updateResolutionOnlyWhenMoving; /* FA6 */                                       \
	bool useDynamicResolutionViewportAsDefaultViewport; /* FA7 */                        \
	bool isDynamicResolutionCurrentlyActivated; /* FA8 */                               \
	std::uint32_t nbFramePause; /* FAC */                                                \
	std::uint32_t nbFramesSinceLastIncrease; /* FB0 */                                   \
	BSTAtomicValue<std::uint32_t> dynamicResolutionDisabled; /* FB4 */                   \
	RenderTargetManager::CreateType create /* FB8 */

		struct RenderTargetManagerLayoutOG
		{
			std::array<RenderTargetProperties, 100> renderTargetDataArray; // 0x000
			RUNTIME_DATA_CONTENT;                                          // 0xC80
		};

#undef RUNTIME_DATA_CONTENT

		static_assert(offsetof(RenderTargetManagerLayoutOG, depthStencilTargetDataArray) == 0xC80);
		static_assert(offsetof(RenderTargetManagerLayoutOG, cubeMapRenderTargetDataArray) == 0xDA0);
		static_assert(offsetof(RenderTargetManagerLayoutOG, renderTargetIDs) == 0xDC4);
		static_assert(offsetof(RenderTargetManagerLayoutOG, depthStencilTargetIDs) == 0xF54);
		static_assert(offsetof(RenderTargetManagerLayoutOG, cubeMapRenderTargetIDs) == 0xF84);
		static_assert(offsetof(RenderTargetManagerLayoutOG, dynamicWidthRatio) == 0xF88);
		static_assert(offsetof(RenderTargetManagerLayoutOG, dynamicHeightRatio) == 0xF8C);
		static_assert(offsetof(RenderTargetManagerLayoutOG, useDynamicResolutionViewportAsDefaultViewport) == 0xFA7);
		static_assert(offsetof(RenderTargetManagerLayoutOG, isDynamicResolutionCurrentlyActivated) == 0xFA8);
		static_assert(sizeof(RenderTargetManagerLayoutOG) == 0xFC0);

#define RUNTIME_DATA_CONTENT                                                                  \
	std::array<std::byte, 12 * 0x1C> depthStencilTargetDataArray; /* C80, 0x1C per entry */    \
	std::array<CubeMapRenderTargetProperties, 1> cubeMapRenderTargetDataArray; /* DD0 */       \
	std::array<std::uint32_t, 100> renderTargetIDs; /* DF4 */                                   \
	std::array<std::uint32_t, 12> depthStencilTargetIDs; /* F84 */                              \
	std::array<std::uint32_t, 1> cubeMapRenderTargetIDs; /* FB4 */                              \
	REX::Float32 dynamicWidthRatio; /* FB8 */                                                   \
	REX::Float32 dynamicHeightRatio; /* FBC */                                                  \
	std::array<std::byte, 0x24> unkFC0; /* FC0 */                                               \
	bool useDynamicResolutionViewportAsDefaultViewport; /* FE4 */                              \
	bool isDynamicResolutionCurrentlyActivated /* FE5 */

		struct RenderTargetManagerLayoutNGAE
		{
			std::array<RenderTargetProperties, 100> renderTargetDataArray; // 0x000
			RUNTIME_DATA_CONTENT;                                          // 0xC80
		};

#undef RUNTIME_DATA_CONTENT

		static_assert(offsetof(RenderTargetManagerLayoutNGAE, depthStencilTargetDataArray) == 0xC80);
		static_assert(offsetof(RenderTargetManagerLayoutNGAE, cubeMapRenderTargetDataArray) == 0xDD0);
		static_assert(offsetof(RenderTargetManagerLayoutNGAE, renderTargetIDs) == 0xDF4);
		static_assert(offsetof(RenderTargetManagerLayoutNGAE, depthStencilTargetIDs) == 0xF84);
		static_assert(offsetof(RenderTargetManagerLayoutNGAE, cubeMapRenderTargetIDs) == 0xFB4);
		static_assert(offsetof(RenderTargetManagerLayoutNGAE, dynamicWidthRatio) == 0xFB8);
		static_assert(offsetof(RenderTargetManagerLayoutNGAE, dynamicHeightRatio) == 0xFBC);
		static_assert(offsetof(RenderTargetManagerLayoutNGAE, useDynamicResolutionViewportAsDefaultViewport) == 0xFE4);
		static_assert(offsetof(RenderTargetManagerLayoutNGAE, isDynamicResolutionCurrentlyActivated) == 0xFE5);
	}
}
