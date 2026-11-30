//
//  GrTextEditor.h
//  GrLib
//
//  Created by Roald Christesen on 04.04.20.
//

#ifndef __GrTextEditor_h__
#define __GrTextEditor_h__

#include "Gr.h"
#include "GrFix.h"
#include "GrComponent.h"
#include "GrRect.h"



class GrView;



class GrTextEditorStyle {
	
protected:
	GrFont *mFont = nullptr;
	GrRGB mColor = { 0, 0, 0 };
	r32_t mFontHeight = 0.0f;		// Font height in pt
	r32_t mIndentLeft = 0.0f;
	r32_t mIndentRight = 0.0f;
	r32_t mTabStep = 100.0f;
	r32_t mSpaceAbove = 0.0f;
	r32_t mSpaceBelow = 0.0f;
	r32_t mLetterSpacing = 0.0f;	// Space between letters
	r32_t mWordSpacing = 0.0f;		// Space between words
};



class GrTextEditorParagraph {
	
protected:
	GrString *mStr = nullptr;
	GrAlignment mAlignment = GrAlignment::Left;
	i32_t mStyleIndex = 0;
};



class GrTextEditor : public GrComponent {
	
protected:
	r32_t mBeamWidth = 2;		// Cursor beam width in pixels
	r32_t mWidth = 800.0f;		// Width in pixels


public:
	GrTextEditor(const GrRectd &rect, i32_t tag = 0) noexcept;
	virtual ~GrTextEditor() noexcept;
	
	virtual const char *className() const noexcept override { return "GrTextEditor"; }


	static GrTextEditor *add(GrView *view, const GrRectd &rect, const char *text = nullptr);
	static GrTextEditor *add(GrView *view, const GrRectd &rect, GrComponent *receiver, GrComponentAction action, i32_t tag, void *infoPtr);

	
	virtual void draw(const GrRectd &dirtyRect) noexcept override;


	virtual r32_t beamWidth() const noexcept { return mBeamWidth; }

	virtual bool setEnabled(bool enabled) noexcept override;
	virtual void setBeamWidth(r32_t beamWidth) noexcept { mBeamWidth = beamWidth; needsDisplay(); }


	virtual void insertText(const char *text) noexcept override;


	virtual void setReceiverComponent(GrComponent *receiver) noexcept override {
		mReceiverComponent = receiver;
	}

	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;
	virtual void handleMouseUp(const GrEvent &event) noexcept override;
	virtual void handleScrollWheel(const GrEvent &event) noexcept override;
	virtual void handleKeyDown(const GrEvent &event) noexcept override;

	virtual void becomeFirstResponder() noexcept override;
	virtual void resignFirstResponder() noexcept override;
};



#endif  /* __GrTextEditor_h__ */
