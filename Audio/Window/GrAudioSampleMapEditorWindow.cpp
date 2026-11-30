//
//  GrAudioSampleMapEditorWindow.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.03.18.
//

#include "GrAudioSampleMapEditorWindow.h"

#include "GrView.h"
#include "GrSplitView.h"
#include "GrButton.h"
#include "GrCheckBox.h"
#include "GrLabel.h"
#include "GrTextField.h"
#include "GrAudioSampleMapView.h"
#include "GrPosRect.h"
#include "GrAudioSampleSoundsTable.h"



GrAudioSampleMapEditorWindow::GrAudioSampleMapEditorWindow(const char *title, const GrRectd &rect, u32_t windowStyle, GrScreen *screen) noexcept : GrWindow(title, rect, windowStyle, screen) {
	
	GrView *rootView = rootViewPtr();
	if (rootView) {

		GrSplitView *splitView = GrSplitView::add(rootView, rootView->rect());
        splitView->setEdgeAligned(GrAlignment::Center, 32, 20, 20, 20);
//		splitView->setEdgeAligned(GrAlignment::TopLeft, 32, 6, 6, 6);
		splitView->setVertical(false);

		GrView *leftView = splitView->addView();
		GrView *rightView = splitView->addView();
		leftView->setEdgeAligned();
		rightView->setEdgeAligned();
        splitView->setViewLimits(1, 420);

		// splitView->setDividerPosition(0, splitView->getWidth() - 204 - 16);

        printf("splitView %f, %f, %f, %f\n", splitView->x(), splitView->y(), splitView->width(), splitView->height());
        
		mSampleMapView = GrAudioSampleMapView::add(leftView, rootView->rect());	// Todo: rootView->getRect()?
		mSampleMapView->setEdgeAligned();
		
		
		{
			GrPosRect posRect(4, 4, 80, 24);
			GrButton *btn = GrButton::add(rootView, posRect, "Map");
			btn->setRadioGroup(1);
			btn->setToggleMode(true);
			btn->select();
			posRect.right();
			btn = GrButton::add(rootView, posRect, "Mode");
			btn->setRadioGroup(1);
			btn->setToggleMode(true);
			posRect.right();
			btn = GrButton::add(rootView, posRect, "Loop");
			btn->setRadioGroup(1);
			btn->setToggleMode(true);
			posRect.right();
			btn = GrButton::add(rootView, posRect, "Reverse");
			btn->setRadioGroup(1);
			btn->setToggleMode(true);
			posRect.right();
			btn = GrButton::add(rootView, posRect, "Position");
			btn->setRadioGroup(1);
			btn->setToggleMode(true);
			posRect.right();
			
			posRect.setWidth(24);
			for (i32_t i = 0; i < 8; i++) {
				char text[100];
				snprintf(text, 100, "%d", i + 1);
				btn = GrButton::add(rootView, posRect, text);
				btn->setRadioGroup(2);
				btn->setToggleMode(true);
				posRect.right();
			}
		}
		
		
		GrView *rightPane = rightView->addView(GrRectd());
		
		GrPosRect posRect(10, 10, 22, 22);
		posRect.setSpacing(4);
		

		posRect.downResetX();
		posRect.setWidth(204);
		posRect.setHeight(200);

		mSoundsTable = new GrAudioSampleSoundsTable(posRect);
		rightPane->addComponent(mSoundsTable);

		GrApp::addObject("GrAudioSampleSoundsTable", "Test Receiver", mSoundsTable);

		
		posRect.down();
		posRect.setHeight(22);

		GrLabel::add(rightPane, posRect, "Pitch");
		posRect.down();
		GrTextField *tf = GrTextField::add(rightPane, posRect);
		tf->setTextAlignment(GrAlignment::Right);
		posRect.down();
		
		GrLabel::add(rightPane, posRect, "Low Pitch");
		posRect.down();
		GrTextField::add(rightPane, posRect);
		posRect.down();
		
		GrLabel::add(rightPane, posRect, "High Pitch");
		posRect.down();
		GrTextField::add(rightPane, posRect);
		posRect.down();
		
		GrLabel::add(rightPane, posRect, "Low Velocity");
		posRect.down();
		GrTextField::add(rightPane, posRect);
		posRect.down();
		
		GrLabel::add(rightPane, posRect, "High Velocity");
		posRect.down();
		GrTextField::add(rightPane, posRect);
		posRect.down();
		
		GrCheckBox::add(rightPane, posRect, "One Shot");
		posRect.down();
		GrCheckBox::add(rightPane, posRect, "Loop");
		posRect.down();
		GrCheckBox::add(rightPane, posRect, "Reverse");
		posRect.down();
        
        rightPane->autoSizeByComponents(0, 0);
	}
}



GrAudioSampleMapEditorWindow::~GrAudioSampleMapEditorWindow() noexcept {
}



void GrAudioSampleMapEditorWindow::setSampleMap(GrAudioSampleMap *sampleMap) noexcept {

	if (mSampleMapView) {
		mSampleMapView->setSampleMap(sampleMap);
		mSampleMap = sampleMap;
	}
	else {
		mSampleMap = nullptr;
	}
}
