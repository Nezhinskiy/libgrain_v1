//
//  GrTextField.h
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#ifndef __GrTextField_h__
#define __GrTextField_h__

#include "Gr.h"
#include "GrFix.h"
#include "GrComponent.h"
#include "GrRect.h"



class GrView;



class GrTextField : public GrComponent {
	
protected:
	
	GrFix mValue = 0;
	GrFix mMin = -1000000;
	GrFix mMax = 1000000;
	GrFix mStep = 1;
	GrFix mBigStep = 10;
		
	bool mStepFlipMode = false;
	bool mPassWordMode = false;

	GrDataType mVarType = GrDataType::Undefined;
	void *mVarPtr = nullptr;

	i32_t mFractionalDigits = 2;
	bool mValueChanged = false;

	r32_t mBeamWidth = 2;

	i32_t mCursorIndex = 0;
	i32_t mSelectionBegin = -1, mSelectionEnd = -1;
	i32_t mSelectionDragStart = -1;
	
	r32_t mTextXOffset = 0;
	r32_t mTextMinXOffset = 0;
	r32_t mTextMaxXOffset = 0;
	bool mCursorMustBeVisible = true;
	
	char *mInfoText = nullptr;
	bool mShowLoupe = false;    // TODO: For search fields
	bool mShowLoupeIfEmpty = false;


public:
	GrTextField(const GrRectd &rect) noexcept;
	virtual ~GrTextField() noexcept;
	
	virtual const char *className() const noexcept override { return "GrTextField"; }


	static GrTextField *add(GrView *view, const GrRectd &rect, const char *text = nullptr, i32_t tag = 0);
	static GrTextField *add(GrView *view, const GrRectd &rect, GrComponent *receiver, GrComponentAction action, i32_t tag, void *infoPtr);

	
	virtual void draw(const GrRectd &dirtyRect) noexcept override;


	virtual r32_t beamWidth() const noexcept { return mBeamWidth; }

	virtual i32_t cursorIndex() const noexcept { return mCursorIndex; }
    virtual i32_t clampedCursorIndex() const noexcept { return Gr::clampInt32(mCursorIndex, 0, textLength()); }
	virtual i32_t selectionBegin() const noexcept { return mSelectionBegin; }
	virtual i32_t selectionEnd() const noexcept { return mSelectionEnd; }
	virtual i32_t selectionLength() const noexcept { return hasSelection() ? mSelectionEnd - mSelectionBegin + 1 : 0; }
	virtual i32_t selectionDragStart() const noexcept{ return mSelectionDragStart; }
	
	virtual bool stepFlipMode() const noexcept { return mStepFlipMode; }
	virtual bool isPassWordMode() const noexcept { return mPassWordMode; }

	
	virtual bool setEnabled(bool enabled) noexcept override;
	virtual void setNumberMode(bool mode) noexcept override;
	virtual void stepNumber(bool useBigStep, bool negative) noexcept override;

	virtual void setBeamWidth(r32_t beamWidth) noexcept { mBeamWidth = beamWidth; needsDisplay(); }

	virtual void setCursorIndex(i32_t cursorIndex) noexcept { mCursorIndex = cursorIndex; needsDisplay(); }
	virtual void setSelectionBegin(i32_t selectionBegin) noexcept { mSelectionBegin = selectionBegin; needsDisplay(); ; }
	virtual void setSelectionEnd(i32_t selectionEnd) noexcept { mSelectionEnd = selectionEnd; needsDisplay(); }
	virtual void setSelectionDragStart(i32_t selectionDragStart) noexcept { mSelectionDragStart = selectionDragStart; }

	virtual bool setSelection(i32_t begin, i32_t end) noexcept;
	virtual bool setCursor(i32_t cursorIndex) noexcept { return setCursor(cursorIndex, false); }
	virtual bool setCursor(i32_t cursorIndex, bool selectionMode) noexcept;
	virtual bool moveCursor(i32_t offset, bool shiftPressed) noexcept;
	virtual bool setCursorToEnd() noexcept { return setCursor(textLength()); }
	virtual bool selectAll() noexcept { return setSelection(0, textLength()); }
	virtual bool selectWordAtCursor() noexcept;
	virtual bool removeSelection() noexcept;
	virtual bool hasSelection() const noexcept { return mSelectionBegin >= 0 && mSelectionEnd > mSelectionBegin; }

	virtual bool removeCharAheadOfCursor() noexcept;
	virtual bool removeSelectedText() noexcept;
	virtual void insertText(const char *text) noexcept override;
	virtual void updateEdit() noexcept;

	
	virtual void setReceiverComponent(GrComponent *receiver) noexcept override {
		mReceiverComponent = receiver;
		if (mReceiverComponent) {
			mReceiverComponent->setTextField(this);
		}
	}
	
	
	
	virtual void disableVariable() noexcept {
		mVarType = GrDataType::Undefined;
		mVarPtr = nullptr;
		mNumberMode = false;
	}

	
	void setVariable(void *ptr, GrDataType dataType) noexcept {
		mVarType = dataType;
		mVarPtr = ptr;
		mNumberMode = true;
	}

	
	void setFractionalDigits(i32_t fractionalDigits) noexcept {
		mFractionalDigits = GR_IN_RANGE(fractionalDigits, 0, GR_FIX_DECIMAL_PRECISION);
	}

	
	GrFix value() const noexcept override { return mValue; }
	i32_t valueAsInt32() const noexcept override { return mValue.int32(); }


	bool setValue(const GrFix &value) noexcept override {
		bool result = mValue.set(value, mMin, mMax, mFractionalDigits);
		char buffer[100];
		mValue.toStr(buffer, 100, GR_FIX_DECIMAL_PRECISION);
		setText(buffer);
		needsDisplay();
		return result;
	}

	bool setValueInt(i32_t value) noexcept override {
		return setValue(GrFix(value));
	}

	virtual void setValueRange(const GrFix &min, const GrFix &max) noexcept override {
		setNumberMode(true);
		mMin = min;
		mMax = max;
	}

	virtual void setValueRangeInt32(i32_t min, i32_t max) noexcept {
		setNumberMode(true);
		mMin.setInt32(min);
		mMax.setInt32(max);
	}
	
	virtual void setValueRangeReal64(r64_t min, r64_t max) noexcept {
		setNumberMode(true);
		mMin.setReal64(min);
		mMax.setReal64(max);
	}

	virtual void setStep(GrFix step, GrFix bigStep) noexcept {
		mStep = step;
		mBigStep = bigStep;
	}

	
	virtual void setStepReal64(r64_t step, r64_t bigStep) noexcept {
		mStep.setReal64(step);
		mBigStep.setReal64(bigStep);
	}

	
	void setStepFlipMode(bool stepFlipMode) noexcept { mStepFlipMode = stepFlipMode; }
	void setPassWordMode(bool passWordMode) noexcept { mPassWordMode = passWordMode; needsDisplay(); }
	void enablePassWordMode() noexcept { setPassWordMode(true); }
	void disablePassWordMode() noexcept { setPassWordMode(false); }
	
	
	void setInfoText(const char *text) noexcept {
		free(mInfoText);
		mInfoText = text ? strdup(text) : nullptr;
		needsDisplay();
	}

		
	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;
	virtual void handleMouseUp(const GrEvent &event) noexcept override;
	virtual void handleScrollWheel(const GrEvent &event) noexcept override;
	virtual void handleKeyDown(const GrEvent &event) noexcept override;

	virtual void becomeFirstResponder() noexcept override;
	virtual void resignFirstResponder() noexcept override;

	
	i32_t cursorIndexAtPos(GrVec2d pos) noexcept;
	void _checkSelectionAndCursor() noexcept;
    
    i32_t copyToPasteboard() noexcept;
    i32_t pasteFromPasteboard() noexcept;
};



#endif  /* __GrTextField_h__ */
