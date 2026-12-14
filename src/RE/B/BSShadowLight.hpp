#pragma once

#include "RE/B/BSLight.hpp"
#include "RE/B/BSTArray.hpp"
#include "RE/N/NiFrustumPlanes.hpp"

namespace RE
{
	class BSCullingProcess;
	class BSShaderAccumulator;
	class NiCamera;

	class __declspec(novtable) BSShadowLight : public BSLight
	{
	public:
		inline static constexpr const auto& RTTI = RTTI::BSShadowLight;
		inline static constexpr const auto& VTABLE = VTABLE::BSShadowLight;

		static constexpr std::size_t RENDER_SLOT = 0x0A;
		static constexpr std::size_t UPDATE_CAMERAS_I_SLOT = 0x0E;

		class ShadowMapData
		{
		public:
			// members
			float                worldToShadow[4][4]; // 0x00 - cached world-to-shadow UV/depth
			NiCamera*            camera;              // 0x40 - allocated lazily
			BSShaderAccumulator* accumulator;         // 0x48
			std::uint32_t        depthStencilTarget;  // 0x50 - logical depth-stencil index
			std::uint32_t        arraySlice;          // 0x54
			NiFrustumPlanes      clipPlanes;          // 0x58
			float                worldUnitsPerTexel; // 0xC8
			std::int32_t         gridQuantizer;       // 0xCC - sign selects the snap direction
			std::int32_t         viewport[4];         // 0xD0 - left, right, top, bottom
			BSCullingProcess*    cullingProcess;      // 0xE0
			std::byte            unkE8;              // 0xE8
			bool                 isFirstMap;         // 0xE9
			bool                 isLastMap;          // 0xEA
			std::byte            unkEB[0x5];         // 0xEB
		};
		static_assert(sizeof(ShadowMapData) == 0xF0);
		static_assert(offsetof(ShadowMapData, worldToShadow) == 0x0);
		static_assert(offsetof(ShadowMapData, camera) == 0x40);
		static_assert(offsetof(ShadowMapData, accumulator) == 0x48);
		static_assert(offsetof(ShadowMapData, depthStencilTarget) == 0x50);
		static_assert(offsetof(ShadowMapData, arraySlice) == 0x54);
		static_assert(offsetof(ShadowMapData, clipPlanes) == 0x58);
		static_assert(offsetof(ShadowMapData, worldUnitsPerTexel) == 0xC8);
		static_assert(offsetof(ShadowMapData, gridQuantizer) == 0xCC);
		static_assert(offsetof(ShadowMapData, viewport) == 0xD0);
		static_assert(offsetof(ShadowMapData, cullingProcess) == 0xE0);
		static_assert(offsetof(ShadowMapData, isFirstMap) == 0xE9);
		static_assert(offsetof(ShadowMapData, isLastMap) == 0xEA);

		// members
		std::uint32_t                   shadowMapCount;        // 0x190
		std::byte                       unk194[0x4];           // 0x194
		ShadowMapData*                  shadowMapData;         // 0x198
		std::uint32_t                   shadowMapDataCapacity; // 0x1A0
		std::byte                       unk1A4[0x4];           // 0x1A4
		std::uint32_t                   shadowMapDataSize;     // 0x1A8
		std::byte                       unk1AC[0xC];           // 0x1AC
		BSTArray<NiPointer<NiAVObject>> shadowCasters;         // 0x1B8
		float                           shadowDepthBias;       // 0x1D0
		std::uint8_t                    unk1D4;                // 0x1D4
		std::byte                       unk1D5[0x3];           // 0x1D5
		float                           unk1D8;                // 0x1D8
		bool                            godrayEmitter;         // 0x1DC
		std::byte                       unk1DD[0x3];           // 0x1DD
		float                           godrayIntensity;       // 0x1E0
		float                           godrayNearClip;        // 0x1E4
		std::uint32_t                   godrayGridResolution;  // 0x1E8
		std::byte                       unk1EC[0x14];          // 0x1EC
	};

	static_assert(sizeof(BSShadowLight) == 0x200);
	static_assert(offsetof(BSShadowLight, shadowMapCount) == 0x190);
	static_assert(offsetof(BSShadowLight, shadowMapData) == 0x198);
	static_assert(offsetof(BSShadowLight, shadowMapDataCapacity) == 0x1A0);
	static_assert(offsetof(BSShadowLight, shadowMapDataSize) == 0x1A8);
	static_assert(offsetof(BSShadowLight, shadowCasters) == 0x1B8);
	static_assert(offsetof(BSShadowLight, shadowDepthBias) == 0x1D0);
	static_assert(offsetof(BSShadowLight, godrayEmitter) == 0x1DC);
	static_assert(offsetof(BSShadowLight, godrayIntensity) == 0x1E0);
	static_assert(offsetof(BSShadowLight, godrayNearClip) == 0x1E4);
	static_assert(offsetof(BSShadowLight, godrayGridResolution) == 0x1E8);
}
