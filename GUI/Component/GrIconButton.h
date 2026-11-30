//
//  GrIconButton.h
//  GrLib
//
//  Created by Roald Christesen on 07.04.15.
//

#ifndef __GrIconButton_h__
#define __GrIconButton_h__

#include "GrButton.h"



class GrIcon;



class GrIconButton : public GrButton {
	
public:
	enum class Style {
		Simple = 0,
		Button,
		Circle,
		CircleButton,
		CircleSelect,
		Tab1,
		Tab2
	};

protected:
	GrIcon *mIcon = nullptr;
	GrIcon *mAltIcon = nullptr;
	Style mStyle = Style::Simple;
	bool mColoredMode = false;

public:
	GrIconButton(const GrRectd &rect, const GrIcon *icon, const GrIcon *altIcon = nullptr) noexcept;
	virtual ~GrIconButton() noexcept;

	virtual const char *className() const noexcept override { return "GrIconButton"; }

	
	static GrIconButton *add(GrView *view, const GrRectd &rect, const GrIcon *icon, const GrIcon *altIcon = nullptr);


	const GrIcon *icon() const noexcept { return mIcon; }
	const GrIcon *altIcon() const noexcept { return mAltIcon; }
	Style style() const noexcept { return mStyle; }
	bool coloredMode() const noexcept { return mColoredMode; }

	void setStyle(Style style) noexcept {
		if (style != mStyle) {
			mStyle = style;
			needsDisplay();
		}
	}

	void setColoredMode(bool coloredMode) noexcept {
		if (coloredMode != mColoredMode) {
			mColoredMode = coloredMode;
			needsDisplay();
		}
	}
	
	
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
};



#endif  /* __GrIconButton_h__ */
