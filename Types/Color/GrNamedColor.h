//
//  GrNamedColor.h
//  GrLib
//
//  Created by Roald Christesen on 18.04.16.
//

#ifndef __GrNamedColor_h__
#define __GrNamedColor_h__


#include "GrRGB.h"
#include "GrColor.h"
#include "GrString.h"



class GrNamedColor : public GrRGB {

public:
	enum {
		GretagMacbethColorCount = 24,
		CrayolaColorCount = 64
	};

	static const GrNamedColor gGretagMacbethColors[GretagMacbethColorCount];
	static const GrNamedColor gCrayolaColors[CrayolaColorCount];

private:
	GrString mName = "Unnamed";

public:
	GrNamedColor(const GrString &name, r32_t r, r32_t g, r32_t b) noexcept : GrRGB(r, g, b) {
		mName = name;
	}

	GrNamedColor(const GrString &name, u32_t hexValue) noexcept {
		mName = name;
		setHex(hexValue);
	}

	~GrNamedColor() noexcept {}
	
	

    GrString name() const noexcept { return mName; }

	static const GrNamedColor gretagMacbethColor(GrGretagMacbethColor index) noexcept {
		return GrNamedColor::gGretagMacbethColors[Gr::clampInt32((i32_t)index, 0, GretagMacbethColorCount - 1)];
	}

	static const r32_t *gretagMacbethColorDataPtr(GrGretagMacbethColor index) noexcept {
		return GrNamedColor::gGretagMacbethColors[Gr::clampInt32((i32_t)index, 0, GretagMacbethColorCount - 1)].mData;
	}

	static const GrNamedColor crayolaColor(GrCrayolaColor index) noexcept {
		return GrNamedColor::gCrayolaColors[Gr::clampInt32((i32_t)index, 0, CrayolaColorCount - 1)];
	}

	static const r32_t *crayolaColorDataPtr(GrCrayolaColor index) noexcept {
		return GrNamedColor::gCrayolaColors[Gr::clampInt32((i32_t)index, 0, CrayolaColorCount - 1)].mData;
	}
};


#endif  /* __GrNamedColor_h__ */
