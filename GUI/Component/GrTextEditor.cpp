//
//  GrTextEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 04.04.20.
//

#include "GrTextEditor.h"
#include "GrView.h"
#include "GrGraphicContext.h"
#include "GrLook.h"
#include "GrEvent.h"
#include "GrRect.h"
#include "GrNSView.h"



GrTextEditor::GrTextEditor(const GrRectd &rect, i32_t tag) noexcept : GrComponent(rect, tag) {
	
	mComponentType = GrComponentType::TextEditor;
	mNSView = [[GrNSView alloc] initForUI:this rect:rect];

	mCanGetFocus = true;
	mRadius = 3;
	mPadding.set(2, 6, 2, 6);
	mTextAlignment = GrAlignment::Left;

	mEditable = true;
	mNumberMode = false;

	setText("0");
}



GrTextEditor::~GrTextEditor() noexcept {
	
}



GrTextEditor *GrTextEditor::add(GrView *view, const GrRectd &rect, const char *text) {

	auto textEditor = (GrTextEditor *)GrComponent::addComponentToView((GrComponent *)new GrTextEditor(rect), view);
	if (textEditor != nullptr) {
		textEditor->setText(text);
	}

	return textEditor;
}



GrTextEditor *GrTextEditor::add(GrView *view, const GrRectd &rect, GrComponent *receiver, GrComponentAction action, i32_t tag, void *infoPtr) {
	
	GrTextEditor *textEditor = nullptr;
	if (view) {
		textEditor = new GrTextEditor(rect, tag);
		if (textEditor) {
//			if (receiver)		TODO:
//				receiver->setTextField(textEditor);
			textEditor->setAction(action, infoPtr);
			view->addComponent(textEditor);
		}
	}

	return textEditor;
}



void GrTextEditor::draw(const GrRectd &dirtyRect) noexcept {
	
	GrGraphicContext context(this);
	context.disableFontSubpixelQuantization();

	
	CGContextRef cgContext = context.cgContext();
	
	/* Todo:!!!
	
	_checkSelectionAndCursor();

	 mLook->drawTextFieldBG(context, this);


	GrRectd contentRect = getContentRect();
	GrRGB bgColor = getUITextFieldBGColor(false);
	GrRGB fgColor = getUITextFieldFGColor(false);
	GrRGB viewColor = getUIViewColor();
	
	bool focused = isKeyComponent();

	if (!mEnabled) {
		bgColor.blend(viewColor, 1.0f - GrApp::getUIDisabledAlpha());
		fgColor.blend(viewColor, 1.0f - GrApp::getUIDisabledAlpha());
	}
	
	 i32_t textLength = getTextLength();
	if (textLength > 0) {

		context.setTextMatrix(1, 0, 0, -1, 0, 0);

		r32_t contentWidth = getContentWidth();
		
		GrRGB fgSelectedColor = getUITextFieldFGColor(true);
		
		
		CGColorRef cgTextColor1 = fgColor.createCGColor();
		CGColorRef cgTextColor2 = fgSelectedColor.createCGColor();
		
		CFStringRef cfStr = nullptr;
		if (isPassWordMode()) {
			char buffer[textLength * 3 + 1];
			for (i32_t i = 0; i < textLength; i++) {
				buffer[i * 3] = 0xE2;
				buffer[i * 3 + 1] = 0x97;
				buffer[i * 3 + 2] = 0x8F;
			}
			buffer[textLength * 3] = 0;
			cfStr = CFStringCreateWithCString(NULL, buffer, kCFStringEncodingUTF8);
		}
		else
			cfStr = CFStringCreateWithCString(NULL, getTextPtr(), kCFStringEncodingUTF8);

		CFMutableAttributedStringRef cfAttrStr = CFAttributedStringCreateMutable(kCFAllocatorDefault, 0);
		CFAttributedStringReplaceString(cfAttrStr, CFRangeMake(0, 0), cfStr);

		CFRange range = CFRangeMake(0, textLength);
		if (range.length > 0) {
			CFAttributedStringSetAttribute(cfAttrStr, range, kCTFontAttributeName, getFont()->getCTFont());
			CFAttributedStringSetAttribute(cfAttrStr, range, kCTForegroundColorAttributeName, cgTextColor1);
		}

		if (focused && getSelectionLength() > 1) {
			CFRange range = CFRangeMake(mSelectionBegin, getSelectionLength() - 1);
			if (range.length > 0) {
				CFAttributedStringSetAttribute(cfAttrStr, range, kCTForegroundColorAttributeName, cgTextColor2);
			}
		}
		
		CTLineRef line = CTLineCreateWithAttributedString(cfAttrStr);
		
		
		// Alignment

		CGFloat ascent, descent, leading;
	 r64_t textWidth = CTLineGetTypographicBounds(line, &ascent, &descent, &leading);

	 mTextMinXOffset = contentWidth - textWidth;

		if (mTextAlignment != GrAlignment::Right) {
			if (mTextMinXOffset > 0)
	 mTextMinXOffset = 0;
	 mTextMaxXOffset = 0;
		}
		else {
	 mTextMaxXOffset = Gr::getClampedReal64(contentWidth - textWidth, 0, contentWidth);
		}

	 r64_t textX = contentRect.mX + mTextXOffset;
	 r64_t textY = getCenterY() + (ascent - descent) / 2;


		// Cursor

	 r64_t cursorOffset = mCursorIndex < 1 ? 0.0 : CTLineGetOffsetForStringIndex(line, mCursorIndex, NULL);
	 r64_t cursorX = textX + cursorOffset;

		if (mCursorMustBeVisible) {
		
	 r64_t newCursorX = cursorX;
			if (cursorX < mPadding.mLeft) {
				newCursorX = mPadding.mLeft;
			}
			else if (cursorX > mRect.mWidth - mPadding.mRight) {
				newCursorX = mRect.mWidth - mPadding.mRight;
			}
		
			if (newCursorX != cursorX) {
	 mTextXOffset += (newCursorX - cursorX);
				textX += (newCursorX - cursorX);
				cursorX = newCursorX;
			}
		}
		
		
		// Read just horizontal position of text and cursor

		Gr::clampReal32(mTextXOffset, mTextMinXOffset, mTextMaxXOffset);
		textX = contentRect.mX + mTextXOffset;
		cursorX = textX + cursorOffset;

		
		// Draw selection background

		if (mSelectionBegin >= 0 && mSelectionEnd > mSelectionBegin) {
			
	 r64_t x1 = textX + CTLineGetOffsetForStringIndex(line, mSelectionBegin, NULL);
	 r64_t x2 = textX + CTLineGetOffsetForStringIndex(line, mSelectionEnd, NULL);
			if (x1 < contentRect.mX)
				x1 = contentRect.mX;
			if (x2 > contentRect.getX2())
				x2 = contentRect.getX2();

	 mLook->drawTextFieldSelectionBG(context, this, x1, x2);
		}


		// Draw cursor
		
		if (mEnabled && focused)
	 mLook->drawTextFieldCursor(context, this, cursorX);


		// Draw text

		CGContextSaveGState(cgContext);
		CGContextClipToRect(cgContext, contentRect.getCGRect());

		CGContextSetTextPosition(cgContext, textX, textY);
		CTLineDraw(line, cgContext);
		CGContextRestoreGState(cgContext);


		// Clean up

		CFRelease(cfStr);
		CFRelease(cfAttrStr);
		CFRelease(line);
		CGColorRelease(cgTextColor1);
		CGColorRelease(cgTextColor2);
	}
	else {
		// Draw the cursor

		if (mEnabled && focused) {
			r32_t x = mTextAlignment == GrAlignment::Right ? getWidth() - mPadding.mRight : mPadding.mLeft;
	 mLook->drawTextFieldCursor(context, this, x);
		}

	}

	if (textLength < 1 && mInfoText) {
		
		GrAlignment alignment = mTextAlignment == GrAlignment::Right ? GrAlignment::Right : GrAlignment::Left;
		
		r32_t alpha = mEnabled ? 0.5f : GrApp::getUIDisabledAlpha();
		context.drawTextInRect(mInfoText, contentRect, getFont(), fgColor, alpha, alignment);
	}
	 */
}



bool GrTextEditor::setEnabled(bool enabled) noexcept {

	bool result = GrComponent::setEnabled(enabled);
	
	if (result && !enabled) {
		needsDisplay();
	}
	
	return result;
}



void GrTextEditor::insertText(const char *text) noexcept {

	if (mText && mEditable && text && strlen(text) > 0) {
		
		needsDisplay();
	}
}



void GrTextEditor::handleMouseDown(const GrEvent &event) noexcept {}



void GrTextEditor::handleMouseDrag(const GrEvent &event) noexcept {}



void GrTextEditor::handleMouseUp(const GrEvent &event) noexcept {}



void GrTextEditor::handleScrollWheel(const GrEvent &event) noexcept {}



void GrTextEditor::handleKeyDown(const GrEvent &event) noexcept {}



void GrTextEditor::becomeFirstResponder() noexcept {}



void GrTextEditor::resignFirstResponder() noexcept {}

