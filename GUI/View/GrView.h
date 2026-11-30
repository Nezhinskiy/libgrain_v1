//
//  GrView.h
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#ifndef __GrView_h__
#define __GrView_h__

#include "Gr.h"
#include "GrComponent.h"
#include "GrGraphicContext.h"
#include "GrRect.h"
#include "GrNSView.h"
#include "GrRefList.h"



class GrMetalView;
class GrSplitView;
class GrScrollView;
class GrScrollBar;
class GrViewport;
class GrImageView;
class GrSignalView;
class GrPartialsView;
class GrMusicScoreView;
class GrMusicSegmentView;
class GrAudioSampleMapView;
class GrBezierValueCurveView;
class GrSeparator;
class GrLabel;
class GrButton;
class GrPopUpButton;
class GrIconButton;
class GrStateSymbolButton;
class GrTransportButton;
class GrCheckBox;
class GrToggle;
class GrTextField;
class GrSlider;
class GrKnob;
class GrProgressBar;
class GrColorWell;
class GrColorWheel;
class GrColorPaletteControl;
class GrGradientControl;
class GrAudioLocationControl;



class GrView : public GrComponent {
    
    friend class GrSplitView;
    
protected:
    GrComponent *mFirstKeyComponent = nullptr;
    GrComponent *mCurrKeyComponent = nullptr;
    
    GrRefList mComponents;
    bool mSplitViewFlag = false;
    GrRectd mDragRect;
    
    
public:
    GrView(i32_t tag = 0) noexcept;
    GrView(const GrRectd &rect, i32_t tag = 0) noexcept;
    virtual ~GrView() noexcept;
    
    virtual const char *className() const noexcept override { return "GrView"; }
    
    static GrView *add(GrView *view) { return add(view, GrRectd()); }
    static GrView *add(GrView *view, const GrRectd &rect);
    
    
    GrComponent *getFirstKeyComponent() const noexcept { return mFirstKeyComponent; }
    GrComponent *getCurrKeyComponent() const noexcept { return mCurrKeyComponent; }
    virtual NSView *nsView() const noexcept override { return mNSView; }
    
    void _init(const GrRectd &rect) noexcept;
    
    bool isComponentIndex(i32_t index) const noexcept { return mComponents.hasIndex(index); }
    GrComponent *getComponent(i32_t index) const noexcept {
        return (GrComponent *)mComponents.refAtIndex(index);
    }
    i32_t getComponentCount() const noexcept { return (i32_t)mComponents.length(); }
    GrRefList *getComponentsPtr() noexcept { return &mComponents; }
    
    GrComponent *getComponentByTag(i32_t tag) const noexcept {
        GrRefListIterator iter(mComponents);
        while (auto c = (GrComponent *)iter.next()) {
            if (c->tag() == tag) {
                return c;
            }
        }
        return nullptr;
    }
    
    bool hasSplitViewFlag() const noexcept { return mSplitViewFlag; }
    
    virtual void deselectRadioGroup(i32_t radioGroup) noexcept override;
    i32_t getRadioValue(i32_t radioGroup) const noexcept;
    
    
    void addView(GrView *view) noexcept;
    virtual void removeView(GrView *view) noexcept;
    virtual GrView *addView(const GrRectd &rect) noexcept;
    
    
    GrComponent *addComponent(GrComponent *component) noexcept;
    
    void removeComponent(GrComponent *component) noexcept;
    
    
    virtual void geometryChanged() noexcept override;
    virtual void autoSizeByComponents(r32_t rightSpacing, r32_t bottomSpacing) noexcept;
    
    virtual void draw(const GrRectd &dirtyRect) noexcept override;
    
    virtual void startDragRect(const GrEvent &event) noexcept;
    
    virtual i32_t printChildComponents(i32_t counter = 0) noexcept override;
    virtual bool hasDescendant(const GrComponent *component) const noexcept override;
    
    
    // Component values and states
    
    GrFix getComponentValue(i32_t tag) noexcept {
        if (GrComponent *c = getComponentByTag(tag))
            return c->value();
        return GrFix(0);
    }
    
    
    bool setComponentValue(i32_t tag, i32_t value) noexcept {
        if (GrComponent *c = getComponentByTag(tag))
            return c->setValue(GrFix(value));
        return false;
    }
    
    bool setComponentValue(i32_t tag, GrFix value) noexcept {
        if (GrComponent *c = getComponentByTag(tag))
            return c->setValue(value);
        return false;
    }
    
    bool setComponentValue(i32_t tag, GrFix &value) noexcept {
        if (GrComponent *c = getComponentByTag(tag))
            return c->setValue(value);
        return false;
    }
    
    bool isComponentEnabled(i32_t tag) noexcept {
        if (GrComponent *c = getComponentByTag(tag))
            return c->isEnabled();
        return false;
    }
    
    void setComponentEnabled(i32_t tag, bool enabled) noexcept {
        if (GrComponent *c = getComponentByTag(tag)) {
            c->setEnabled(enabled);
        }
    }
    
    bool isComponentSelected(i32_t tag) noexcept {
        if (GrComponent *c = getComponentByTag(tag))
            return c->isSelected();
        return false;
    }
    
    void setComponentSelected(i32_t tag, bool selected) noexcept {
        if (GrComponent *c = getComponentByTag(tag))
            c->setSelected(selected);
    }
    
    bool setComponentText(i32_t tag, const char *text) noexcept {
        if (GrComponent *c = getComponentByTag(tag))
            c->setText(text);
        return false;
    }
    
    void hideComponent(i32_t tag) noexcept {
        if (GrComponent *c = getComponentByTag(tag))
            return c->hide();
    }
    
    void showComponent(i32_t tag) noexcept {
        if (GrComponent *c = getComponentByTag(tag))
            return c->show();
    }
    
    void setComponentVisibility(i32_t tag, bool visibility) noexcept {
        if (GrComponent *c = getComponentByTag(tag))
            return c->setVisibility(visibility);
    }
};



#endif  /* __GrView_h__ */
