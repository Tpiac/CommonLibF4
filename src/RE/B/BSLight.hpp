#pragma once

#include "RE/B/BSSpinLock.hpp"
#include "RE/B/BSTArray.hpp"
#include "RE/N/NiLight.hpp"
#include "RE/N/NiMatrix3.hpp"
#include "RE/N/NiPointer.hpp"
#include "RE/N/NiRefObject.hpp"

namespace RE
{
	class BSCullingProcess;
	class BSFadeNode;
	class BSMultiBoundRoom;
	class BSPortal;
	class BSPortalGraph;
	class NiCullingProcess;

	class __declspec(novtable) BSLight : public NiRefObject
	{
	public:
		inline static constexpr const auto& RTTI = RTTI::BSLight;
		inline static constexpr const auto& VTABLE = VTABLE::BSLight;

		enum class Shape : std::uint32_t
		{
			kNone = 0,
			kDirectional = 1,
			kUnk1 = kDirectional,
			kPoint = 2,
			kHemisphere = 3,
			kUnk4 = 4,
			kBox = 5,
			kCone = 6
		};

		struct BoxShape
		{
			NiPoint3 center;      // 0x00
			NiPoint3 halfExtents; // 0x0C
		};
		static_assert(sizeof(BoxShape) == 0x18);
		static_assert(offsetof(BoxShape, halfExtents) == 0xC);

		struct ConeShape
		{
			float     exponent;     // 0x00
			float     cosineCutoff; // 0x04
			std::byte unk08[0x10];  // 0x08
		};
		static_assert(sizeof(ConeShape) == 0x18);
		static_assert(offsetof(ConeShape, cosineCutoff) == 0x04);

		BSLight() = delete;
		BSLight(const BSLight&) = delete;
		BSLight(BSLight&&) = delete;
		auto operator=(const BSLight&) -> BSLight& = delete;
		auto operator=(BSLight&&) -> BSLight& = delete;

		// add
		virtual void SetLight(NiLight* a_light); // 0x02
		virtual bool IsShadowLight();            // 0x03

		[[nodiscard]] auto GetShape() const noexcept -> Shape
		{
			return static_cast<Shape>(shape);
		}

		void InvalidateSpotCone()
		{
			if (GetShape() == Shape::kCone) {
				spotConeGeometry.reset();
			}
		}

		[[nodiscard]] auto GetSourceLight() const noexcept -> NiLight*
		{
			return light.get();
		}

		// members
		float         currentFade;   // 0x010
		float         luminance;     // 0x014
		std::uint32_t cullResult;    // 0x018
		std::byte     unk01C[0x44];   // 0x01C
		NiMatrix3     rotation;      // 0x060
		std::byte     unk090[0x10];   // 0x090
		union
		{
			float    angularExponent;
			BoxShape box;
			ConeShape cone;
		};                                                    // 0x0A0
		NiPointer<NiLight>          light;                     // 0x0B8
		void*                       associationHead;          // 0x0C0
		void*                       associationTail;          // 0x0C8
		std::uint32_t               associationCount;         // 0x0D0
		std::byte                   unk0D4[4];                // 0x0D4
		void*                       associationAllocator;     // 0x0D8
		BSSpinLock                  associationLock;          // 0x0E0
		std::byte                   unk0E8[8];                // 0x0E8
		BSTArray<BSMultiBoundRoom*> rooms;                    // 0x0F0
		BSTArray<BSPortal*>         portals;                  // 0x108
		std::byte                   unk120[0x18];             // 0x120
		BSPortalGraph*              portalGraph;              // 0x138
		BSCullingProcess*           cullingProcess;           // 0x140
		NiPointer<NiAVObject>       spotConeGeometry;         // 0x148
		std::byte                   unk150[8];                // 0x150
		void*                       projectedTexture;         // 0x158
		std::byte                   unk160[0x11];             // 0x160
		bool                        specialList;              // 0x171
		bool                        field172;                 // 0x172 - creation policy is unnamed
		bool                        portalStrict;             // 0x173
		std::byte                   unk174;                   // 0x174
		bool                        field175;                 // 0x175
		bool                        field176;                 // 0x176
		bool                        field177;                 // 0x177
		bool                        specular;                 // 0x178
		bool                        attenuationOnly;          // 0x179
		bool                        zeroRoughness;            // 0x17A
		bool                        suppressRim;              // 0x17B
		std::byte                   unk17C[2];                // 0x17C
		bool                        excludeFromPointLuminance; // 0x17E
		std::byte                   unk17F;                   // 0x17F
		std::uint32_t               shape;                    // 0x180
		std::byte                   unk184[0xC];              // 0x184
	};

	static_assert(offsetof(BSLight, currentFade) == 0x10);
	static_assert(offsetof(BSLight, luminance) == 0x14);
	static_assert(offsetof(BSLight, cullResult) == 0x18);
	static_assert(offsetof(BSLight, rotation) == 0x60);
	static_assert(offsetof(BSLight, angularExponent) == 0xA0);
	static_assert(offsetof(BSLight, box) == 0xA0);
	static_assert(offsetof(BSLight, cone) == 0xA0);
	static_assert(offsetof(BSLight, box) + offsetof(BSLight::BoxShape, halfExtents) == 0xAC);
	static_assert(offsetof(BSLight, cone) + offsetof(BSLight::ConeShape, cosineCutoff) == 0xA4);
	static_assert(offsetof(BSLight, light) == 0xB8);
	static_assert(offsetof(BSLight, associationHead) == 0xC0);
	static_assert(offsetof(BSLight, associationTail) == 0xC8);
	static_assert(offsetof(BSLight, associationCount) == 0xD0);
	static_assert(offsetof(BSLight, associationAllocator) == 0xD8);
	static_assert(offsetof(BSLight, associationLock) == 0xE0);
	static_assert(offsetof(BSLight, rooms) == 0xF0);
	static_assert(offsetof(BSLight, portals) == 0x108);
	static_assert(offsetof(BSLight, portalGraph) == 0x138);
	static_assert(offsetof(BSLight, cullingProcess) == 0x140);
	static_assert(offsetof(BSLight, spotConeGeometry) == 0x148);
	static_assert(offsetof(BSLight, projectedTexture) == 0x158);
	static_assert(offsetof(BSLight, specialList) == 0x171);
	static_assert(offsetof(BSLight, field172) == 0x172);
	static_assert(offsetof(BSLight, portalStrict) == 0x173);
	static_assert(offsetof(BSLight, field175) == 0x175);
	static_assert(offsetof(BSLight, field176) == 0x176);
	static_assert(offsetof(BSLight, field177) == 0x177);
	static_assert(offsetof(BSLight, specular) == 0x178);
	static_assert(offsetof(BSLight, attenuationOnly) == 0x179);
	static_assert(offsetof(BSLight, zeroRoughness) == 0x17A);
	static_assert(offsetof(BSLight, suppressRim) == 0x17B);
	static_assert(offsetof(BSLight, excludeFromPointLuminance) == 0x17E);
	static_assert(offsetof(BSLight, shape) == 0x180);
	static_assert(sizeof(BSLight) == 0x190);
}
