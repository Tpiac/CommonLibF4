#pragma once

#include "RE/B/BSShader.hpp"
#include "RE/I/ImageSpaceEffect.hpp"

namespace RE
{
	class __declspec(novtable) BSImagespaceShader :
		public BSShader // 0x000
	{
	public:
		inline static constexpr const auto& RTTI = RTTI::BSImagespaceShader;
		inline static constexpr const auto& VTABLE = VTABLE::BSImagespaceShader;

		struct RuntimeData
		{
			// The secondary base moves with the runtime-sized BSShader base.
			ImageSpaceEffect imageSpaceEffect; // 0x000
			const char*      className;        // 0x0B0
			const char*      sourcePrefix;     // 0x0B8
			std::byte        unkC0[0x68];      // 0x0C0
		};
		static_assert(offsetof(RuntimeData, className) == 0xB0);
		static_assert(offsetof(RuntimeData, sourcePrefix) == 0xB8);
		static_assert(sizeof(RuntimeData) == 0x128);

		struct ShaderMacro
		{
			const char* name;  // 0x00
			const char* value; // 0x08
		};
		static_assert(offsetof(ShaderMacro, value) == 0x08);
		static_assert(sizeof(ShaderMacro) == 0x10);

		[[nodiscard]] auto GetRuntimeData() noexcept -> RuntimeData&
		{
			return *reinterpret_cast<RuntimeData*>(reinterpret_cast<std::byte*>(this) + 0x118);
		}

		[[nodiscard]] auto GetRuntimeData() const noexcept -> const RuntimeData&
		{
			return *reinterpret_cast<const RuntimeData*>(reinterpret_cast<const std::byte*>(this) + 0x118);
		}

		[[nodiscard]] auto GetShaderClassName() noexcept -> const char*&
		{
			return GetRuntimeData().className;
		}

		[[nodiscard]] auto GetShaderClassName() const noexcept -> const char* const&
		{
			return GetRuntimeData().className;
		}

		[[nodiscard]] auto GetSourcePrefix() noexcept -> const char*&
		{
			return GetRuntimeData().sourcePrefix;
		}

		[[nodiscard]] auto GetSourcePrefix() const noexcept -> const char* const&
		{
			return GetRuntimeData().sourcePrefix;
		}

		[[nodiscard]] ShaderMacro* GetShaderMacros(ShaderMacro* a_macros)
		{
			return a_macros;
		}

	private:
		std::byte unk118[0x128]; // 0x118
	};
}
