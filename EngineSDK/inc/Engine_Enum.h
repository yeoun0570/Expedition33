#ifndef Engine_Enum_h__
#define Engine_Enum_h__

namespace Engine
{
	enum class WINMODE { FULL, WIN, END };

	enum class RENDERGROUP { PRIORITY, NONBLEND, BLEND, UI, END };

	enum class STATE { RIGHT, UP, LOOK, POSITION, END };

	enum class D3DTS { VIEW, PROJ, END };

	enum class V_SLOT { OBJECT, FRAME, BONE, END };

	enum class P_SAMPLER_SLOT { LINEAR_SAMPLER, POINT_SAMPLER };

	enum class P_CB_SLOT { LIGHT, MATERIAL, END };

	enum class LIGHT { DIRECTIONAL, POINT, END };

	enum class DIMK { LBUTTON, RBUTTON, WHEEL, END };
		 
	enum class DIMM { X, Y, Z, END };

}
#endif // Engine_Enum_h__
