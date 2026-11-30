//
//  GrTextField.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#include "GrTextField.h"
#include "GrView.h"
#include "GrGraphicContext.h"
#include "GrLook.h"
#include "GrEvent.h"
#include "GrRect.h"
#include "GrNSView.h"



GrTextField::GrTextField(const GrRectd &rect) noexcept : GrComponent(rect, 0) {
	
	mComponentType = GrComponentType::TextField;
	mNSView = [[GrNSView alloc] initForUI:this rect:rect];

	mCanGetFocus = true;
	mRadius = 3;
	mPadding.set(2, 6, 2, 6);
	mTextAlignment = GrAlignment::Left;

	mEditable = true;
	mNumberMode = false;

	setText("0");
}



GrTextField::~GrTextField() noexcept {
	
	free(mInfoText);
}



GrTextField *GrTextField::add(GrView *view, const GrRectd &rect, const char *text, i32_t tag) {

	auto textField = (GrTextField *)GrComponent::addComponentToView((GrComponent *)new GrTextField(rect), view);
	if (textField != nullptr) {
		textField->setText(text);
		textField->setTag(tag);
	}

	return textField;
}



GrTextField *GrTextField::add(GrView *view, const GrRectd &rect, GrComponent *receiver, GrComponentAction action, i32_t tag, void *infoPtr) {
	
	GrTextField *textField = nullptr;
	if (view) {
		textField = new GrTextField(rect);
		if (textField) {
			textField->setTag(tag);
			if (receiver)
				receiver->setTextField(textField);
			textField->setAction(action, infoPtr);
			view->addComponent(textField);
		}
	}

	return textField;
}



void GrTextField::draw(const GrRectd &dirtyRect) noexcept {
	
	GrGraphicContext context(this);
	context.disableFontSubpixelQuantization();

	
	CGContextRef cgContext = context.cgContext();
	
	_checkSelectionAndCursor();

	mLook->drawTextFieldBG(context, this);


	GrRectd contentRect = this->contentRect();
	GrRGB bgColor = uiTextFieldBGColor(false);
	GrRGB fgColor = uiTextFieldFGColor(false);
	GrRGB viewColor = uiViewColor();
	
	bool focused = isKeyComponent();

	if (!mEnabled) {
		bgColor.setBlend(viewColor, 1.0f - GrApp::uiDisabledAlpha());
		fgColor.setBlend(viewColor, 1.0f - GrApp::uiDisabledAlpha());
	}
	
	i32_t textLength = this->textLength();
	if (textLength > 0) {

		context.setTextMatrix(1, 0, 0, -1, 0, 0);

		r32_t contentWidth = this->contentWidth();
		
		GrRGB fgSelectedColor = uiTextFieldFGColor(true);
		
		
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
			cfStr = CFStringCreateWithCString(NULL, textUtf8(), kCFStringEncodingUTF8);

		CFMutableAttributedStringRef cfAttrStr = CFAttributedStringCreateMutable(kCFAllocatorDefault, 0);
		CFAttributedStringReplaceString(cfAttrStr, CFRangeMake(0, 0), cfStr);

		CFRange range = CFRangeMake(0, textLength);
		if (range.length > 0) {
			CFAttributedStringSetAttribute(cfAttrStr, range, kCTFontAttributeName, font()->getCTFont());
			CFAttributedStringSetAttribute(cfAttrStr, range, kCTForegroundColorAttributeName, cgTextColor1);
		}

		if (focused && selectionLength() > 1) {
			CFRange range = CFRangeMake(mSelectionBegin, selectionLength() - 1);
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
			mTextMaxXOffset = Gr::clampReal64(contentWidth - textWidth, 0, contentWidth);
		}

		r64_t textX = contentRect.mX + mTextXOffset;
		r64_t textY = centerY() + (ascent - descent) / 2;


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

        mTextXOffset = Gr::clampReal32(mTextXOffset, mTextMinXOffset, mTextMaxXOffset);
		textX = contentRect.mX + mTextXOffset;
		cursorX = textX + cursorOffset;

		
		// Draw selection background

		if (mSelectionBegin >= 0 && mSelectionEnd > mSelectionBegin) {
			
			r64_t x1 = textX + CTLineGetOffsetForStringIndex(line, mSelectionBegin, NULL);
			r64_t x2 = textX + CTLineGetOffsetForStringIndex(line, mSelectionEnd, NULL);
			if (x1 < contentRect.mX)
				x1 = contentRect.mX;
			if (x2 > contentRect.x2())
				x2 = contentRect.x2();

			mLook->drawTextFieldSelectionBG(context, this, x1, x2);
		}


		// Draw cursor
		
		if (mEnabled && focused)
			mLook->drawTextFieldCursor(context, this, cursorX);


		// Draw text

		CGContextSaveGState(cgContext);
		CGContextClipToRect(cgContext, contentRect.cgRect());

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
			r32_t x = mTextAlignment == GrAlignment::Right ? width() - mPadding.mRight : mPadding.mLeft;
			mLook->drawTextFieldCursor(context, this, x);
		}

	}

	if (textLength < 1 && mInfoText) {
		
		GrAlignment alignment = mTextAlignment == GrAlignment::Right ? GrAlignment::Right : GrAlignment::Left;
		
		r32_t alpha = mEnabled ? 0.5f : GrApp::uiDisabledAlpha();
		context.drawTextInRect(mInfoText, contentRect, alignment, font(), fgColor, alpha);
	}
}



bool GrTextField::setEnabled(bool enabled) noexcept {

	bool result = GrComponent::setEnabled(enabled);
	
	if (result && !enabled) {
		mCursorIndex = 0;
		needsDisplay();
	}
	
	return result;
}



void GrTextField::setNumberMode(bool mode) noexcept {

	if (mode != mNumberMode) {
		mNumberMode = mode;
		if (mNumberMode) {
			mValue = 0;
			setTextAlignment(GrAlignment::Right);
			needsDisplay();
		}
	}
}



void GrTextField::stepNumber(bool useBigStep, bool negative) noexcept {
	
	GrFix step = useBigStep ? mBigStep : mStep;
	if (negative)
		step =- step;
	
	bool valueChanged = false;

	char buffer[100];
	mValue.toStr(buffer, 100, GR_FIX_DECIMAL_PRECISION);

	GrFix newValue = mValue;
	newValue += step;

	step.toStr(buffer, 100, GR_FIX_DECIMAL_PRECISION);
	
	if (mStepFlipMode)
		newValue.flip(mMin, mMax);
	else
		newValue.clamp(mMin, mMax);

	newValue.toStr(buffer, 100, GR_FIX_DECIMAL_PRECISION);

	valueChanged = newValue != mValue;
	setValue(newValue);
	setCursorToEnd();

		
	// Update receiver (if one is connected) and fire action
	
	if (valueChanged) {
		fireAction();
	}
}



bool GrTextField::setSelection(i32_t begin, i32_t end) noexcept {

	bool changed = false;
	
	i32_t max = textLength();
	
	Gr::swapMinInt32(begin, end);
	GR_CLAMP(begin, 0, max);
	GR_CLAMP(end, 0, max);
	
	if (begin != mSelectionBegin || end != mSelectionEnd) {
		mSelectionBegin = begin;
		mSelectionEnd = end;
		changed = true;
	}

	if (mCursorIndex != end) {
		mCursorIndex = end;
		changed = true;
	}

	if (changed) {
		_checkSelectionAndCursor();
		needsDisplay();
	}
	
	return changed;
}



bool GrTextField::setCursor(i32_t cursorIndex, bool selectionMode) noexcept {
	
	if (selectionMode)
		setSelection(mSelectionDragStart, cursorIndex);
	else {
		removeSelection();
	}
	
    cursorIndex = Gr::clampInt32(cursorIndex, 0, textLength());
	if (cursorIndex != mCursorIndex) {
		mCursorIndex = cursorIndex;
		needsDisplay();
		return true;
	}
	
	return false;
}



bool GrTextField::moveCursor(i32_t offset, bool shiftPressed) noexcept {

	i32_t newCursorIndex = Gr::clampInt32(mCursorIndex + offset, 0, textLength());
	if (newCursorIndex != mCursorIndex) {
		if (shiftPressed) {
			if (mSelectionDragStart < 0)
				mSelectionDragStart = mCursorIndex;
		}
		setCursor(newCursorIndex, shiftPressed);
	}
	else if (!shiftPressed)
		removeSelection();

	return false;
}



bool GrTextField::selectWordAtCursor() noexcept {
	
	bool result = false;

	if (mText) {

		i32_t n = textLength();
		i32_t begin = 0;
		i32_t end = n;
		char c;

		for (i32_t i = mCursorIndex - 1; i >= 0; i--) {
			
			if (mText->charAtIndex(i, c)) {
				if (c == ' ' || c == '\t') {
					begin = i + 1;
					break;
				}
			}
		}
	
		for (i32_t i = mCursorIndex; i < n; i++) {
	
			if (mText->charAtIndex(i, c)) {
				if (c == ' ' || c == '\t') {
					end = i;
					break;
				}
			}
		}
	
		if (begin != mSelectionBegin || end != mSelectionEnd) {
			mSelectionBegin = begin;
			mSelectionEnd = end;
			mCursorIndex = end;
			needsDisplay();
			return true;
		}
	
	}

	return result;
}


	
bool GrTextField::removeSelection() noexcept {
	
	if (mSelectionBegin >= 0) {
		mSelectionBegin = -1;
		mSelectionEnd = -1;
		mSelectionDragStart = -1;
		needsDisplay();
		return true;
	}
		
	return false;
}



bool GrTextField::removeCharAheadOfCursor() noexcept {

	if (mText && mEditable && mCursorIndex > 0) {
		
		mText->remove(mCursorIndex - 1, 1);
		mCursorIndex--;
		needsDisplay();
		return true;
	}
	
	return false;
}



bool GrTextField::removeSelectedText() noexcept {

	if (mText && mEditable && hasSelection()) {

		mText->remove(mSelectionBegin, mSelectionEnd - mSelectionBegin);
		setCursor(mSelectionBegin);
		mSelectionBegin = -1;
		mSelectionDragStart = -1;
		needsDisplay();
		return true;
	}
	
	return false;
}



void GrTextField::insertText(const char *text) noexcept {

	if (mText && mEditable && text && strlen(text) > 0) {

		removeSelectedText();
		i32_t lengthBeforeInsert = textLength();
		mText->insert(text, mCursorIndex);
		i32_t lengthAfterInsert = textLength();
		mCursorIndex += (lengthAfterInsert - lengthBeforeInsert);
		
		needsDisplay();
	}
}



void GrTextField::updateEdit() noexcept {
	
	bool valueChanged = false;

	if (mNumberMode && mText) {
		
		GrFix newValue(mText->utf8());
		newValue.setPrecision(mFractionalDigits);
		valueChanged = newValue != mValue;
		setValue(newValue);

		if (valueChanged) {
			transmit();
			selectAll();
			fireAction();
		}
	}
	else {
		transmit();
//		selectAll();
		fireAction();
	}
}



void GrTextField::handleMouseDown(const GrEvent &event) noexcept {
	
	mCursorMustBeVisible = true;

	if (event.isMouseDoubleClicked()) {
		selectWordAtCursor();
	}
	else {

		i32_t newCursorIndex = cursorIndexAtPos(event.getMouseDownPos());

		if (event.isShiftPressedOnly()) {
			if (hasSelection()) {
				if (newCursorIndex < mSelectionBegin)
					mSelectionDragStart = mSelectionEnd;
				else if (newCursorIndex > mSelectionEnd)
					mSelectionDragStart = mSelectionBegin;
				else if (std::abs(newCursorIndex - mSelectionBegin) < std::abs(newCursorIndex - mSelectionEnd))
					mSelectionDragStart = mSelectionEnd;
				else
					mSelectionDragStart = mSelectionBegin;
			}
			else
				mSelectionDragStart = mCursorIndex;
		}
		else
			mSelectionDragStart = newCursorIndex;
		
		setCursor(newCursorIndex, mSelectionDragStart);
	}
}



void GrTextField::handleMouseDrag(const GrEvent &event) noexcept {
	
	mCursorMustBeVisible = true;
		
	i32_t newCursorIndex = cursorIndexAtPos(event.getMousePos());
	setCursor(newCursorIndex, true);
}



void GrTextField::handleMouseUp(const GrEvent &event) noexcept {
	
	mCursorMustBeVisible = true;

	if (isDelayed()) {
		fireAction();
	}
		
	if (hit(event) && isToggleMode()) {
		toggleSelection();
	}
		
	dehighlight();
}



void GrTextField::handleScrollWheel(const GrEvent &event) noexcept {
	
	mCursorMustBeVisible = false;
	mTextXOffset += event.getDeltaX() * GrApp::scrollWheelSpeed();
	needsDisplay();
}



void GrTextField::handleKeyDown(const GrEvent &event) noexcept {
	
	mCursorMustBeVisible = true;


	i32_t newCursorIndex = -1;
	i32_t keyChar = event.getKeyChar();

	if (event.getKeyCharactersCount() == 1) {
			
		if (event.isCommandPressedOnly()) {
			switch (keyChar) {
				case 'a':
					selectAll();
					break;

                case 'c':
                    copyToPasteboard();
                    break;

                case 'v':
                    pasteFromPasteboard();
                    break;

                case 'x':
                    if (copyToPasteboard() > 0)
                        removeSelectedText();
                    break;
			}
		}
		else {
			switch (keyChar) {
				case NSEnterCharacter:
				case NSCarriageReturnCharacter:
					updateEdit();
					selectAll();
					break;
						
				case NSBackspaceCharacter:
				case NSDeleteCharacter:
					if (isEditable()) {
						if (hasSelection())
							removeSelectedText();
						else
							removeCharAheadOfCursor();
					}
					break;
						
				case NSUpArrowFunctionKey:
					if (isNumberMode())
						stepNumber(event.isShiftPressedOnly(), false);
					else
						newCursorIndex = 0;
					break;
						
				case NSDownArrowFunctionKey:
					if (isNumberMode())
						stepNumber(event.isShiftPressedOnly(), true);
					else
						newCursorIndex = textLength();
					break;
						
				case NSLeftArrowFunctionKey:
					moveCursor(-1, event.isShiftPressed());
					break;
						
				case NSRightArrowFunctionKey:
					moveCursor(1, event.isShiftPressed());
					break;
						
				default:
					if (isEditable()) {
						if (!isNumberMode() || GrString::unicharIsNumeric(keyChar)) {
							_interpretKeyEvents(event);
						}
					}
					break;
			}
		}
	}
		
	if (newCursorIndex >= 0) {
		if (event.isShiftPressed()) {
			if (selectionDragStart() < 0)
				setSelectionDragStart(clampedCursorIndex());
		}
		else
			setSelectionDragStart(-1);

		setCursor(newCursorIndex, event.isShiftPressed());
	}
}



void GrTextField::becomeFirstResponder() noexcept {

	selectAll();
}



void GrTextField::resignFirstResponder() noexcept {

	updateEdit();
	mCursorIndex = 0;
	mSelectionBegin = mSelectionEnd = -1;
	needsDisplay();
}



i32_t GrTextField::cursorIndexAtPos(GrVec2d pos) noexcept {

	i32_t cursorIndex = -1;
	
	if (hasText()) {
		
		_checkSelectionAndCursor();

		GrRectd contentRect = this->contentRect();
	
		CFStringRef cfStr = CFStringCreateWithCString(NULL, textUtf8(), kCFStringEncodingUTF8);
		CFMutableAttributedStringRef cfAttrStr = CFAttributedStringCreateMutable(kCFAllocatorDefault, 0);
		CFAttributedStringReplaceString(cfAttrStr, CFRangeMake(0, 0), cfStr);
	
		CFRange range = CFRangeMake(0, mText->length());
		if (range.length > 0)
			CFAttributedStringSetAttribute(cfAttrStr, range, kCTFontAttributeName, font()->getCTFont());
	
		CTLineRef line = CTLineCreateWithAttributedString(cfAttrStr);
		r64_t textX = contentRect.mX + mTextXOffset;

		r64_t minDelta = FLT_MAX;
		for (i32_t i = 0; i <= textLength(); i++) {
			r64_t cx = textX + CTLineGetOffsetForStringIndex(line, i, NULL);
			r64_t delta = std::fabs(pos.mX - cx);
			if (delta < minDelta) {
				minDelta = delta;
				cursorIndex = i;
			}
		}
	
		CFRelease(cfStr);
		CFRelease(cfAttrStr);
		CFRelease(line);
	}
	
	return cursorIndex;
}



void GrTextField::_checkSelectionAndCursor() noexcept {

    mSelectionBegin = Gr::clampInt32(mSelectionBegin, 0, textLength());
    mSelectionEnd = Gr::clampInt32(mSelectionEnd, mSelectionBegin, textLength());
	if (selectionLength() > 0)
        mCursorIndex = Gr::clampInt32(mCursorIndex, mSelectionBegin, mSelectionEnd);
}



i32_t GrTextField::copyToPasteboard() noexcept {
    
    i32_t result = 0;

    if (mText && hasSelection()) {
        mText->copyToPasteboard(mSelectionBegin, mSelectionEnd - mSelectionBegin);
        result = selectionLength();
    }
    
    return result;
}



i32_t GrTextField::pasteFromPasteboard() noexcept {
    
    i32_t result = 0;

    if (mText) {

        if (hasSelection()) {
            mCursorIndex = mSelectionBegin;
            mText->remove(mSelectionBegin, mSelectionEnd - mSelectionBegin);
            removeSelection();
        }
        
        result = mText->pasteFromPasteboard(mCursorIndex);
        mCursorIndex += result;

        needsDisplay();
    }
    
    return result;
}
