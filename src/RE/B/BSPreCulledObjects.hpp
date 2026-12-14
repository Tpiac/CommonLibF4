#pragma once

namespace RE
{
	class NiAVObject;
}

namespace RE::BSPreCulledObjects
{
	[[nodiscard]]
	inline auto QTempDisabled() -> bool
	{
		using FuncType = decltype(&QTempDisabled);
		static const auto FUNC = REL::Relocation<FuncType>{ ID::BSPreCulledObjects::QTempDisabled };
		return FUNC();
	}

	inline void SetTempDisabled(bool a_disabled, bool a_notify)
	{
		using FuncType = decltype(&SetTempDisabled);
		static const auto FUNC = REL::Relocation<FuncType>{ ID::BSPreCulledObjects::SetTempDisabled };
		FUNC(a_disabled, a_notify);
	}

	class ObjectRecord
	{
	public:
		// members
		NiAVObject* object;	 // 0x00
		std::uint32_t flags; // 0x08 - To-Do
	};

	static_assert(sizeof(ObjectRecord) == 0x10);
}
