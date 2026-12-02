#pragma once

#include "RE/B/BSShader.hpp"
#include "RE/I/ImageSpaceEffect.hpp"

namespace RE
{
	class __declspec(novtable) BSImagespaceShader :
		public BSShader // 000
	{
	public:
		struct ShaderMacro
		{
			const char* name;	// 00
			const char* value;	// 08
		};

		[[nodiscard]] ShaderMacro* GetShaderMacros(ShaderMacro* a_macros)
		{
			return a_macros;
		}
	};
}