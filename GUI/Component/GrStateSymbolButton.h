//
//  GrStateSymbolButton.h
//  GrLib
//
//  Created by Roald Christesen on 02.10.16.
//

#ifndef __GrStateSymbolButton_h__
#define __GrStateSymbolButton_h__

#include "GrButton.h"



class GrStateSymbolButton : public GrButton {

public:
	enum class Symbol : i16_t {
		OnOff = 0,
	};
	
protected:
	Symbol mSymbol = Symbol::OnOff;
	
	
public:
	GrStateSymbolButton(const GrRectd &rect, i32_t tag) noexcept;
	~GrStateSymbolButton() noexcept;

	virtual const char *className() const noexcept override { return "GrStateSymbolButton"; }


	static GrStateSymbolButton *add(GrView *view, const GrRectd &rect, i32_t tag = 0);

	
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	virtual void fireAction() noexcept override;

	
	Symbol symbol() const noexcept { return mSymbol; }
	void setSymbol(Symbol symbol) noexcept { mSymbol = symbol; needsDisplay(); }
};



#endif  /* __GrStateSymbolButton_h__ */
