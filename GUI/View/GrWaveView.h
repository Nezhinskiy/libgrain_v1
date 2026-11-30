//
//  GrWaveView.h
//  GrLib
//
//  Created by Roald Christesen on 13.05.17.
//

#ifndef __GrWaveView_h__
#define __GrWaveView_h__

#include "GrComponent.h"
#include "GrColor.h"
#include "GrBorder.h"



class GrWave;



class GrWaveView : public GrComponent {

protected:
	GrWave *mWave = nullptr;

public:
	GrWaveView(const GrRectd &rect) noexcept;
	~GrWaveView() noexcept;
	
	virtual const char *className() const noexcept override { return "GrWaveView"; }

	virtual void draw(const GrRectd &dirtyRect) noexcept override;

	void setWave(GrWave *wave) noexcept;
};



#endif  /* __GrWaveView_h__ */
