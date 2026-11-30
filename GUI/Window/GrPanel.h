//
//  GrPanel.h
//  GrLib
//
//  Created by Roald Christesen on 02.06.14.
//

#ifndef __GrPanel_h__
#define __GrPanel_h__

#include "GrRefOb.h"
#include "GrNSPanel.h"
#include "GrRect.h"
#include "GrScreen.h"



class GrScreen;
class GrView;
class GrComponent;
class GrButton;



class GrPanel : public GrRefOb  {

public:
	
	enum {
		PanelStyleTitled = 1 << 0,
		PanelStyleClosable = 1 << 1,
		PanelStyleUtility = 1 << 2,
		PanelStyleNonactivating = 1 << 3,
		PanelStyleResizable = 1 << 4,

		PanelStyleDefault = PanelStyleTitled | PanelStyleClosable | PanelStyleUtility | PanelStyleNonactivating
	};
	
	
protected:
	GrNSPanel *mNSPanel = nullptr;
	GrView *mRootView = nullptr;
	GrButton *mCloseButton = nullptr;
	
	r64_t mMargin = 10.0;
	r64_t mSpacing = 6.0;
	r64_t mButtonX = -1.0;
	bool mCanBecomeKeyWindow = false;
	
public:
	GrPanel(const GrRectd &rect, GrScreen *screen = nullptr, u32_t panelStyle = PanelStyleDefault) noexcept;
	~GrPanel() noexcept;
	

	GrView *getRootView() { return mRootView; }
	bool canBecomeKeyWindow() { return mCanBecomeKeyWindow; }

	r64_t getMargin() const noexcept { return mMargin; }
	void setMargin(r64_t margin) noexcept { mMargin = margin; }

	
	void orderFront() noexcept;
	void makeKeyAndOrderFront() noexcept;
	void runModal() noexcept;
	void close() noexcept;
	
	static void _closeButtonAction(GrComponent *component, i32_t tag, void *infoPtr);
	void addCloseButton(const char *label = nullptr) noexcept;
	GrButton *addButton(r64_t width, const char *label = nullptr, i32_t tag = 0) noexcept;
};



#endif  /* __GrPanel_h__ */
