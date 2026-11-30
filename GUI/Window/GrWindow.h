//
//  GrWindow.h
//  GrLib
//
//  Created by Roald Christesen on 02.06.14.
//

#ifndef __GrWindow_h__
#define __GrWindow_h__

#include "Gr.h"
#include "GrRefOb.h"
#include "GrScreen.h"
#include "GrNSWindow.h"
#include "GrRect.h"
#include "GrString.h"



class GrView;
class GrComponent;



class GrWindow : public GrRefOb {

public:
	
	enum {
		STYLE_BORDERLESS = 0,
		STYLE_TITLED = 1 << 0,
		STYLE_CLOSABLE = 1 << 1,
		STYLE_MINIATURIZABLE = 1 << 2,
		STYLE_RESIZABLE = 1 << 3,
		STYLE_UNIFIED_TITLE_AND_TOOLBAR = 1 << 4,
		STYLE_FULL_SCREEN = 1 << 5,
		STYLE_FULL_SIZE_CONTENT_VIEW = 1 << 6,
		
		STYLE_DEFAULT = STYLE_TITLED | STYLE_CLOSABLE | STYLE_MINIATURIZABLE | STYLE_RESIZABLE
	};
	
	enum class BackingStoreType : i16_t {
		Retained = 0,
		Nonretained = 1,
		Buffered = 2
	};

	
private:
    GrString mTitle = "Untitled";
    i32_t mTag = -1;

	GrNSWindow *mNSWindow = nullptr;
	GrView *mRootView = nullptr;
	
	bool mCanBecomeKeyWindow = true;
    bool mIsKeyWindow = false;

	
public:
	GrWindow(const char *title) noexcept;
	GrWindow(const char *title, const GrRectd &rect, u32_t windowStyle, GrScreen *screen) noexcept;

	virtual ~GrWindow() noexcept;

	virtual const char *className() { return "GrWindow"; }


	GrRectd bounds() const noexcept;
	
    const GrString title() const noexcept { return mTitle; }
	void setTitle(const GrString &title) noexcept;

    i32_t tag() const noexcept { return mTag; }
    void setTag(i32_t tag) noexcept { mTag = tag; }

    void orderFront() noexcept;
	void makeKeyWindow() noexcept;
	void makeKeyAndOrderFront() noexcept;
	
	void close() noexcept;
	

	GrView *rootViewPtr() const noexcept { return mRootView; }
	GrRectd rootViewBounds() const noexcept;
	GrView *setView(const GrRectd &rect) noexcept;
    bool hasComponent(const GrComponent *component) const noexcept;
    
    
    GrNSWindow *nsWindowPtr() const noexcept { return mNSWindow; }

	void setCanBecomeKeyWindow(bool canBecomeKeyWindow) noexcept { mCanBecomeKeyWindow = canBecomeKeyWindow; }
	bool canBecomeKeyWindow() const noexcept { return mCanBecomeKeyWindow; }
    virtual void becomeKeyWindow() noexcept;

    bool isKeyWindow() const noexcept { return mIsKeyWindow; }
    bool setIsKeyWindow(bool isKeyWindow) noexcept {
        bool result = mIsKeyWindow != isKeyWindow;
        mIsKeyWindow = isKeyWindow;
        return result;
    }
    
    
    void selectNextKeyView() noexcept {}
	
	void setFirstResponder(GrComponent *component) noexcept;
	void makeFirstResponder(GrComponent *component) noexcept;
	void resignFirstResponder() noexcept;
	
	void needsDisplay() const noexcept;
    void firstResponderNeedsDisplay() const noexcept;
	
	
private:
	void _init(const char *title, const GrRectd &rect, u32_t windowStyle, GrScreen *screen) noexcept;
};



#endif  /* __GrWindow_h__ */
