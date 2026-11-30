//
//  GrValueComponent.h
//  GrLib
//
//  Created by Roald Christesen on 17.11.15.
//

#ifndef __GrValueComponent_h__
#define __GrValueComponent_h__

#include "Gr.h"
#include "GrFix.h"
#include "GrComponent.h"



class GrValueComponent : public GrComponent {

protected:
	GrFix mValue;
	GrFix mMin;
	GrFix mMax;
	GrFix mOffset;
	GrFix mDefault;
	GrFix mStep;
	GrFix mBigStep;

	i32_t mFractionalDigits = 2;
	i32_t mDisplayPrecision = 2;
	bool mDisplaysValue = false;
	bool mIndicatorVisibility = true;
	r64_t mTrackSize = 4.0;
	r64_t mHandleSize = 8.0;

	GrFix mRememberedValue;

	
public:
	GrValueComponent(const GrRectd &rect) noexcept : GrValueComponent(rect, 0) {}
	GrValueComponent(const GrRectd &rect, i32_t tag) noexcept;
	virtual ~GrValueComponent() noexcept;

	virtual const char *className() const noexcept override { return "GrValueComponent"; }
	
	
	virtual GrFix value() const noexcept override { return mValue; }

	virtual bool setValue(const GrFix &value) noexcept override {
		if (mValue.set(value, mMin, mMax, mFractionalDigits)) {
			updateRepresentations();
			needsDisplay();
			return true;
		}
		return false;
	}

	virtual void setRange(GrFix min, GrFix max) noexcept {
		mMin = min;
		mMax = max;
	}

	virtual void setRange(i32_t min, i32_t max) noexcept {
		mMin = GrFix(min);
		mMax = GrFix(max);
	}
	
	
	void setDisplayPrecision(i32_t value) noexcept { mDisplayPrecision = value; needsDisplay(); }


	virtual i32_t valueAsInt32() const noexcept override { return mValue.int32(); }
	virtual r64_t valueAsReal64() const noexcept override { return mValue.real64(); }

	
	GrFix minValue() const noexcept { return mMin; }
	GrFix maxValue() const noexcept { return mMax; }
	GrFix offsetValue() const noexcept { return mOffset; }
    GrFix defaultValue() const noexcept { return mDefault; }
	GrFix valueStep() const noexcept { return mStep; }
	GrFix valueBigStep() const noexcept { return mBigStep; }
	i32_t fractionalDigits() const noexcept { return mFractionalDigits; }
	i32_t displayPrecision() const noexcept { return mDisplayPrecision; }
	
	GrFix rememberedValue() const noexcept { return mRememberedValue; }

	r64_t normalizedValue() const noexcept {
		r64_t value = mValue.real64();
		r64_t min = mMin.real64();
		r64_t max = mMax.real64();
		return (value - min) / (max - min);
	}

	r64_t normalizedOffsetValue() const noexcept {
		r64_t offset = mOffset.real64();
		r64_t min = mMin.real64();
		r64_t max = mMax.real64();
		return (offset - min) / (max - min);
	}

	bool shouldDisplayValue() const noexcept { return mDisplaysValue; }
	bool isIndicatorVisible() const noexcept { return mIndicatorVisibility; }
	r64_t trackSize() const noexcept { return mTrackSize; }
	r64_t handleSize() const noexcept { return mHandleSize; }

	
	void setTrackSize(r64_t trackSize) noexcept { mTrackSize = trackSize; needsDisplay(); }
	void setHandleSize(r64_t handleSize) noexcept { mHandleSize = handleSize; needsDisplay(); }
	void enableValueDisplay() noexcept { setDisplaysValue(true); }
	void disableValueDisplay() noexcept { setDisplaysValue(false); }
	void setDisplaysValue(bool value) noexcept { mDisplaysValue = value; needsDisplay(); }
	
	void setUp(GrFix min, GrFix max, GrFix offset, GrFix defaultValue, GrFix step, GrFix bigStep) noexcept;
	void setUpInt(i32_t min, i32_t max, i32_t offset, i32_t def, i32_t step, i32_t bigStep) noexcept;
	void setUpReal(r64_t min, r64_t max, r64_t offset, r64_t def, r64_t step, r64_t bigStep) noexcept;
	void setFractionalDigits(i32_t fractionalDigits) noexcept;

	virtual void setTextField(GrTextField *textField) noexcept override;
	virtual void setByComponent(GrComponent *component) noexcept override;
	
	void setIndicatorVisibility(bool indicatorVisibility) noexcept { mIndicatorVisibility = indicatorVisibility; needsDisplay(); }
	void hideIndicator() noexcept { setIndicatorVisibility(false); }
	void showIndicator() noexcept { setIndicatorVisibility(true); }
	
	void removeGradient() noexcept;

	
	virtual void handleMouseDown(const GrEvent &event) noexcept override {
		mRememberedValue = mValue;
	}
};



#endif  /* __GrValueComponent_h__ */
