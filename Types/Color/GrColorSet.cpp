//
//  GrColorSet.cpp
//  GrLib
//
//  Created by Roald Christesen on 23.11.19.
//

#include "GrColorSet.h"



GrColorSet::GrColorSet() noexcept {

    mColors.reserve(8);
}



GrColorSet::~GrColorSet() noexcept {
}



bool GrColorSet::hasColor(i32_t index) const noexcept {

	if (isColorIndex(index)) {
		i32_t g = index >> 6;
		return mFlags[g] & (0x1UL << (index - (g << 6)));
	}
	
	return false;
}



void GrColorSet::_setHasColor(i32_t index, bool flag) noexcept {
	
	if (isColorIndex(index)) {
		i32_t g = index >> 6;
		u64_t mask = 0x1UL << (index - (g << 6));
		flag ? mFlags[g] |= mask : mFlags[g] &= ~mask;
	}
}



void GrColorSet::setColor(i32_t index, const GrRGB &color) noexcept {
	
	setColor(index, color.red(), color.green(), color.blue());
}



void GrColorSet::setColor(i32_t index, r32_t r, r32_t g, r32_t b) noexcept {

    try {

        Gr::exc(!isColorIndex(index), Gr::ERR_SPECIFIC);

        bool existingColorReplaced = false;

        for (auto &indexedColor : mColors) {
            if (index == indexedColor.mIndex) {
                indexedColor.mColor.set(r, g, b);
                existingColorReplaced = true;
                break;
            }
        }

        if (!existingColorReplaced) {
            mColors.push_back(GrIndexedColor(index, r, g, b));
            _setHasColor(index, true);
        }
    }
    catch (gr_err_t excValue) {
        // TODO: Error handling!
    }
    catch (const std::exception &e) {
        // Todo: Message to app
    }
}



void GrColorSet::setColor(i32_t index, r32_t value) noexcept {
	
	setColor(index, value, value, value);
}



void GrColorSet::setColor(i32_t index, const GrRGB &color1, const GrRGB &color2, r32_t mix) noexcept {
	
	setColor(index, GrRGB(color1, color2, mix));
}



void GrColorSet::setColor(i32_t index, const GrHSV &color) noexcept {

	setColor(index, GrRGB(color));
}



const GrRGB GrColorSet::colorAtIndex(i32_t index) const noexcept {
	
    static GrRGB defaultColor(0.0f, 0.0f, 0.0f);

    if (hasColor(index)) {
		
        for (auto &indexedColor : mColors) {
			if (index == indexedColor.mIndex) {
				return indexedColor.mColor;
			}
		}
	}
	
	return defaultColor;
}



void GrColorSet::initUiColors() noexcept {
	
	GrRGB color(0, 157, 203, 255);
	GrRGB viewColor(49, 56, 63, 255);
	GrRGB iBeamColor(0, 157, 203, 255);


	setColor(Gr::UI_COLOR_VIEW, viewColor);

	
	// Label
	
	setColor(Gr::UI_COLOR_LABEL, viewColor, GrRGB::gWhite, 0.5f);
	
	
	// Line
	
	setColor(Gr::UI_COLOR_LINE, viewColor, GrRGB::gBlack, 0.1f);
	
	
	// Focus frame

	setColor(Gr::UI_COLOR_FOCUS_FRAME, color, viewColor, 0.6f);
	
	
	
	// BG, FG
	
	setColor(Gr::UI_COLOR_BG, viewColor, GrRGB::gWhite, 0.1f);
	setColor(Gr::UI_COLOR_BG_SELECTED, color);
	setColor(Gr::UI_COLOR_BG_HIGHLIGHTED, viewColor, GrRGB::gWhite, 0.18f);
	color *= 1.25f;
	setColor(Gr::UI_COLOR_BG_SELECTED_HIGHLIGHTED, color);
	
	setColor(Gr::UI_COLOR_FG, viewColor, GrRGB::gWhite, 0.85f);
	setColor(Gr::UI_COLOR_FG_SELECTED, viewColor, GrRGB::gWhite, 0.95f);
	setColor(Gr::UI_COLOR_FG_HIGHLIGHTED, GrRGB::gWhite);
	setColor(Gr::UI_COLOR_FG_SELECTED_HIGHLIGHTED, GrRGB::gWhite);
	
	
	// TextField
	
	setColor(Gr::UI_COLOR_TEXTFIELD_BG, viewColor, GrRGB::gBlack, 0.1f);
	setColor(Gr::UI_COLOR_TEXTFIELD_BG_FOCUSED, viewColor, GrRGB::gWhite, 0.1f);
	setColor(Gr::UI_COLOR_TEXTFIELD_BG_SELECTED, GrRGB::gWhite);
	
	setColor(Gr::UI_COLOR_TEXTFIELD_FG, viewColor, GrRGB::gWhite, 0.7f);
	setColor(Gr::UI_COLOR_TEXTFIELD_FG_FOCUSED, viewColor, GrRGB::gWhite, 0.9f);
	setColor(Gr::UI_COLOR_TEXTFIELD_FG_SELECTED, 0.1f);

	setColor(Gr::UI_COLOR_TEXTFIELD_IBEAM, iBeamColor);

	
	
	// Title
	
	setColor(Gr::UI_COLOR_TITLE_BG, viewColor, GrRGB::gBlack, 0.1f);
	setColor(Gr::UI_COLOR_TITLE_BG_SELECTED, viewColor, GrRGB::gBlack, 0.1f);
	setColor(Gr::UI_COLOR_TITLE_BG_HIGHLIGHTED, viewColor, GrRGB::gBlack, 0.1f);
	setColor(Gr::UI_COLOR_TITLE_BG_SELECTED_HIGHLIGHTED, viewColor, GrRGB::gBlack, 0.1f);
	setColor(Gr::UI_COLOR_TITLE_BG_DISBALED, viewColor, GrRGB::gBlack, 0.1f);
	setColor(Gr::UI_COLOR_TITLE_BG_SELECTED_DISBALED, viewColor, GrRGB::gBlack, 0.1f);
	
	setColor(Gr::UI_COLOR_TITLE_FG, viewColor, GrRGB::gWhite, 0.5f);
	setColor(Gr::UI_COLOR_TITLE_FG_SELECTED, viewColor, GrRGB::gWhite, 0.5f);
	setColor(Gr::UI_COLOR_TITLE_FG_HIGHLIGHTED, viewColor, GrRGB::gWhite, 0.5f);
	setColor(Gr::UI_COLOR_TITLE_FG_SELECTED_HIGHLIGHTED, viewColor, GrRGB::gWhite, 0.5f);
	setColor(Gr::UI_COLOR_TITLE_FG_DISBALED, viewColor, GrRGB::gWhite, 0.25f);
	setColor(Gr::UI_COLOR_TITLE_FG_SELECTED_DISBALED, viewColor, GrRGB::gWhite, 0.25f);
	
	setColor(Gr::UI_COLOR_MARKER, color);
	
	setColor(Gr::UI_COLOR_SWITCH, 0);	// TODO:!!!!!!
	setColor(Gr::UI_COLOR_SWITCH_SELECTED, 0);
	setColor(Gr::UI_COLOR_SWITCH_HIGHLIGHTED, 0);
	setColor(Gr::UI_COLOR_SWITCH_SELECTED_HIGHLIGHTED, 0);
	
	setColor(Gr::UI_COLOR_TRACK, viewColor, GrRGB::gBlack, 0.3f);
	setColor(Gr::UI_COLOR_HANDLE, viewColor, GrRGB::gWhite, 0.75f);
	setColor(Gr::UI_COLOR_INDICATOR, viewColor, GrRGB::gWhite, 0.15f);
	
	
	// Editor
	
	setColor(Gr::UI_COLOR_EDITOR_BG, viewColor, GrRGB::gBlack, 0.4f);
	setColor(Gr::UI_COLOR_EDITOR_FG, viewColor, GrRGB::gWhite, 0.75f);
	setColor(Gr::UI_COLOR_EDITOR_COLOR1, 0.2f, 0.4f, 0.8f);	// TODO:!!!!!
	setColor(Gr::UI_COLOR_EDITOR_COLOR2, 0.2f, 0.8f, 0.4f);
	
	
	// Grid
	
	setColor(Gr::UI_COLOR_GRID, viewColor, GrRGB::gWhite, 0.06f);
	setColor(Gr::UI_COLOR_SUBGRID, viewColor, GrRGB::gWhite, 0.03f);


	//
	
	setColor(Gr::UI_COLOR_DISPLAY_BG, viewColor, GrRGB::gBlack, 0.5f);
	setColor(Gr::UI_COLOR_DISPLAY_TEXT, 0, 1, 0);
	setColor(Gr::UI_COLOR_DISPLAY_BORDER, 0, 0, 1);
	
	setColor(Gr::UI_COLOR_WAVE_BG, viewColor, GrRGB::gBlack, 0.4f);
	setColor(Gr::UI_COLOR_WAVE_BG_SELECTED, viewColor, GrRGB::gBlack, 0.2f);
	setColor(Gr::UI_COLOR_WAVE, color);
}
