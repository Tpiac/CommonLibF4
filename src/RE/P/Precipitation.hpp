#pragma once

#include "RE/B/BSFixedString.hpp"
#include "RE/N/NiPoint3.hpp"
#include "RE/N/NiPointer.hpp"

namespace RE
{
	class BSCullingProcess;
	class BSParticleShaderCubeEmitter;
	class BSGeometry;
	class BSShaderAccumulator;
	class NiCamera;

	class __declspec(novtable) Precipitation
	{
	public:
		inline static constexpr const auto& RTTI = RTTI::Precipitation;
		inline static constexpr const auto& VTABLE = VTABLE::Precipitation;

		struct OcclusionMapData
		{
			OcclusionMapData();

			// members
			std::byte field_0x0[0x40];	   // 0x00 - unused
			NiPointer<NiCamera> camera;	   // 0x40
			NiPointer<BSShaderAccumulator> accumulator; // 0x48 - render mode 14
			std::byte field_0x50[0x8];	   // 0x50 - unused
			BSCullingProcess* cullingProcess; // 0x58 - owning
		};

		static_assert(offsetof(OcclusionMapData, camera) == 0x40);
		static_assert(offsetof(OcclusionMapData, accumulator) == 0x48);
		static_assert(offsetof(OcclusionMapData, cullingProcess) == 0x58);
		static_assert(sizeof(OcclusionMapData) == 0x60);

		using OcclusionMatrix = float[4][4];

		virtual ~Precipitation(); // 0x00

		static void RenderOcclusionMap()
		{
			using FuncType = decltype(&Precipitation::RenderOcclusionMap);
			static const auto FUNC = REL::Relocation<FuncType>(ID::Precipitation::RenderOcclusionMap);
			std::invoke(FUNC);
		}

		void RenderOcclusionMapImpl(BSParticleShaderCubeEmitter* a_emitter)
		{
			using FuncType = decltype(&Precipitation::RenderOcclusionMapImpl);
			static const auto FUNC = REL::Relocation<FuncType>(ID::Precipitation::RenderOcclusionMapImpl);
			std::invoke(FUNC, this, a_emitter);
		}

		// Reads the camera's previous world rotation before rewriting it.
		// The callee releases its camera reference on return.
		void ComputeProjection(NiPointer<NiCamera> a_camera)
		{
			using FuncType = decltype(&Precipitation::ComputeProjection);
			static const auto FUNC = REL::Relocation<FuncType>(ID::Precipitation::ComputeProjection);
			std::invoke(FUNC, this, a_camera);
		}

		[[nodiscard]]
		static auto GetOcclusionEnabled() -> bool&
		{
			static const auto DATA = REL::Relocation<bool*>(ID::Precipitation::OcclusionEnabled);
			return *DATA;
		}

		// Per-weather side length of the occlusion box.
		[[nodiscard]]
		static auto GetBoxSize() -> REX::Float32&
		{
			static const auto DATA = REL::Relocation<REX::Float32*>(ID::Precipitation::BoxSize);
			return *DATA;
		}

		[[nodiscard]]
		static auto GetDirection() -> NiPoint3&
		{
			static const auto DATA = REL::Relocation<NiPoint3*>(ID::Precipitation::Direction);
			return *DATA;
		}

		// Write-only for the engine; its only reader is the emitter copy.
		[[nodiscard]]
		static auto GetOcclusionMatrix() -> OcclusionMatrix&
		{
			static const auto DATA = REL::Relocation<OcclusionMatrix*>(ID::Precipitation::OcclusionMatrix);
			return *DATA;
		}

		// members
		std::byte field_0x8[0x8];						  // 0x08
		OcclusionMapData occlusionData;					  // 0x10
		BSFixedString wetnessEnvMap;					  // 0x70
		std::byte wetnessEnvMapTexture[0x80 - 0x78];	  // 0x78 - resource handle
		NiPointer<BSGeometry> precipParticleGeometry;	  // 0x80
		NiPointer<BSGeometry> prevPrecipParticleGeometry; // 0x88
		REX::Float32 precipUpdateValue;					  // 0x90 - constructed 4096.0
		REX::Float32 precipFadeScale;					  // 0x94 - constructed 1.0
		REX::Float32 prevPrecipFade;						  // 0x98 - constructed 1.0
		REX::Float32 wetness;							  // 0x9C
	};

	static_assert(offsetof(Precipitation, occlusionData) == 0x10);
	static_assert(offsetof(Precipitation, wetness) == 0x9C);
	static_assert(sizeof(Precipitation) == 0xA0);
}
