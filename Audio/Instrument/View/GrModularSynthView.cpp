//
//  GrModularSynthView.cpp
//  GrLib
//
//  Created by Roald Christesen on 25.08.16.
//

#include "GrModularSynthView.h"
#include "GrGraphicContext.h"
#include "GrNSView.h"
#include "GrAudio.h"
#include "GrModularSynth.h"
#include "GrModularSynthEditor.h"
#include "GrSynthModule.h"
#include "GrSynthWire.h"
#include "GrSynthEditor.h"
#include "GrLine.h"
#include "GrBezier.h"
#include "GrBezierValueCurveView.h"
#include "GrBezierValueCurve.h"


#include "GrView.h"
#include "GrPanel.h"
#include "GrMenu.h"



GrModularSynthView::GrModularSynthView(const GrRectd &rect)  noexcept : GrViewport(rect) {

	mComponentType = GrComponentType::ModularSynthView;
	mDelayed = true;

	mCanGetFocus = true;
	mPadding.set(3.0f);
	
	mKeepProportions = true;
	setRange(-1000, 1000, -1000, 1000);
	
	
	mContextMenu = buildContextMenu();
	mWireContextMenu = buildWireContextMenu();
}



GrModularSynthView::~GrModularSynthView() noexcept {
	
	delete mContextMenu;
	delete mWireContextMenu;
}



GrModularSynthView *GrModularSynthView::add(GrView *view, const GrRectd &rect) {

	return (GrModularSynthView *)GrComponent::addComponentToView((GrComponent *)new GrModularSynthView(rect), view);
}



void GrModularSynthView::draw(const GrRectd &dirtyRect) noexcept {

    GrGraphicContext gc(this);
    gc.save();

	mBGColor = uiColor(Gr::UI_COLOR_EDITOR_BG);
	mFGColor = uiColor(Gr::UI_COLOR_EDITOR_FG);

    clearBG(gc, mBGColor);
    transformGraphicContext(gc);
    
    const char *centerMessage = nullptr;

    
	if (mSynth != nullptr) {

        mScale = height() / Gr::maxOfReal64(mRange.height(), FLT_EPSILON);
        mHitTolerance = widthFromView(3.0f);

        if (mDragMode == DragMode::Select) {
            mHighlightMode = mSynth->highlightedModuleCount() > 0;
        }
        else {
            mHighlightMode = mSynth->selectedModuleCount() > 0;
        }

		drawWires(gc, dirtyRect);
		drawModules(gc, dirtyRect);

        if (mSynth->moduleCount() < 1) {
            centerMessage = "Synth has no Modules";
        }

		if (mDragMode == DragMode::NewWire) {
			drawNewWire(gc, posFromView(mDragMousePos));
		}
	}
    else {
        centerMessage = "Nothing connected";
    }


    gc.restore();

    
    if (mDragMode == DragMode::Select) {
        drawDragRect(gc, mDragRect);
    }
    
    if (mInputSelectFlag == true) {
        drawInputSelector(gc, dirtyRect);
    }

    if (centerMessage != nullptr) {
        drawCenteredMessage(gc, centerMessage, GrApp::titleUiFont(), mFGColor);
    }


    if (GrApp::isDebugInfoInViews()) {
        
        GrVec2d pos(10, 10);
        char buffer[256];
        
        snprintf(buffer, sizeof(buffer), "%f, %f - %f, %f", mRange.mMinX, mRange.mMaxX, mRange.mMinY, mRange.mMaxY);
        gc.drawDebugText(buffer, pos);

        if (mSynth != nullptr) {
            snprintf(buffer, sizeof(buffer), "filePath: %s", mSynth->hasFilePath() ? mSynth->filePath().utf8() : "");
            gc.drawDebugText(buffer, pos);
        }

        gc.drawDebugInt32("mDragMode", (i32_t)mDragMode, pos);
        gc.drawDebugReal32("mScale", mScale, pos);
        gc.drawDebugReal32("mHitTolerance", mHitTolerance, pos);

        snprintf(buffer, sizeof(buffer), "mDragMousePos: %f, %f", mDragMousePos.mX, mDragMousePos.mY);
        gc.drawDebugText(buffer, pos);

        if (mSynth != nullptr) {
            snprintf(buffer, sizeof(buffer), "mSynth moduleCount: %d", mSynth->moduleCount());
            gc.drawDebugText(buffer, pos);
            snprintf(buffer, sizeof(buffer), "mSynth wireCount: %d", mSynth->wireCount());
            gc.drawDebugText(buffer, pos);
        }
    }

    
	drawFocusFrame(gc);
}



void GrModularSynthView::handleMouseDown(const GrEvent &event) noexcept {
	
    mMouseDownPos = event.getMouseDownPos();
	
	if (event.isAltPressedOnly()) {
		mDragMode = DragMode::ZoomView;
		return;
	}


	if (mSynth != nullptr) {

        if (mInputSelectFlag == true) {
            
            // The input selector is displayed, so the mouse click goes there

            if (mInputSelector.handleMouseClick(mMouseDownPos) == true) {
                
                GrSynthWire wireDescription(mInputSelector.sourceModule(),
                                            mInputSelector.destinationModule(),
                                            mInputSelector.sourceConnectorIndex(),
                                            mInputSelector.destinationConnectorIndex());

                if (wireDescription.isPlugable()) {
                    
                    if (mSynth->wireExists(&wireDescription) == false) {
                        
                        mSynth->removeWire(wireDescription.getDestination(), wireDescription.getDestinationConnectorIndex());
                        mSynth->addWire(&wireDescription);
                        mSynth->updateNetwork();
                        checkEditor();
                    }
                }

                needsDisplay();
            }
            
            mInputSelectFlag = false;
            return;
        }
        
        
		GrVec2d pos = posFromView(event.getMousePos());

        i32_t moduleCount = mSynth->moduleCount();
		for (i32_t i = moduleCount - 1; i >= 0; i--) {
			
            auto synthModule = mSynth->moduleAtIndex(i);
			if (synthModule != nullptr) {
				
				if (synthModule->hitConnector(pos, mHitTolerance, GrSynthConnector::FLAG_INPUT_ALL) == true) {
					
					editModuleConnector(synthModule->editConnector());
					synthModule->resetConnectorHitIndex();

					needsDisplay();
					return;
				}

				if (synthModule->hitOutputConnector(pos, mHitTolerance) == true) {

					mSynth->deselectAllModules();
					mDragMousePos = event.getMousePos();
					mDragMode = DragMode::NewWire;
					mSourceModule = synthModule;
					mSourceOutputConnector = synthModule->hitConnector();
					mDestinationModule = nullptr;
					mInputSelector.setSourceModule(synthModule);
					mInputSelector.setSourceConnectorIndex(synthModule->connectorHitIndex());

					needsDisplay();
					return;
				}
			
				if (synthModule->hit(pos, mHitTolerance) == true) {
					
					mHitModule = synthModule;
					mDragMode = DragMode::Module;
					mSynth->rememberAllModulePos();

					if (synthModule->isSelected() == false) {

                        if (event.isShiftPressedOnly() == false) {
                            mSynth->deselectAllModules();
                        }
						
						synthModule->select();
						editModule(synthModule);
						needsDisplay();
					}
					else if (event.isShiftPressedOnly()) {
						
						synthModule->deselect();
						needsDisplay();
					}
					else {
						editModule(synthModule);
					}
					
					return;
				}
			}
		}
		
		
		mHitWire = nullptr;
		
		if (mHitModule == nullptr) {
			mHitWire = getWireCenterAtViewPos(mMouseDownPos, mWireWidth * 1.5f);
			if (mHitWire != nullptr) {
				editWire(mHitWire);
				needsDisplay();
				return;
			}

			mHitWire = getWireAtPos(mMouseDownPos, mHitTolerance);
			if (mHitWire != nullptr) {
				if (event.isCommandPressedOnly()) {
					mSynth->removeWire(mHitWire);
					mSynth->updateNetwork();
					checkEditor();
				}
				else if (event.isControlPressedOnly()) {
					mHitWire->toggleMute();
					mSynth->updateNetwork();
					needsDisplay();
					checkEditor();
				}
			}
		}
		

		if (mHitModule == nullptr && mHitWire == nullptr) {
			if (event.isShiftPressedOnly() == false) {
				mSynth->deselectAllModules();
			}
			
			startDragRect(event.getMouseDownPos());
			mDragMode = DragMode::Select;
			editSynth();
		}
	}
}



void GrModularSynthView::handleRightMouseDown(const GrEvent &event) noexcept {
	
	if (mSynth != nullptr) {

		mMouseDownPos = event.getMouseDownPos();

		GrVec2d menuPos = mMouseDownPos;
		menuPos.translate(2, 8);

		mHitWire = getWireAtPos(mMouseDownPos, mHitTolerance);
		if (mHitWire != nullptr) {
			if (mWireContextMenu != nullptr) {
				mWireContextMenu->popUp(this, menuPos);
			}
		}
        else {
            if (mContextMenu != nullptr) {
                mContextMenu->setItemEnabled(MENU_ITEM_SAVE, mSynth->hasFilePath());
                mContextMenu->popUp(this, menuPos);
            }
		}

		event.rightMousePressedFinished();
	}
}



void GrModularSynthView::handleMouseDrag(const GrEvent &event) noexcept {

	
	if (mDragMode == DragMode::ZoomView) {
		dragZoom(event);
		return;
	}
	
	
	if (mSynth != nullptr) {
		
		if (mDragMode == DragMode::Module) {
			if (mHitModule != nullptr) {
				mSynth->dragSelectedModules(deltaFromView(event.getMouseDragDelta()));
				needsDisplay();
			}
		}
		else if (mDragMode == DragMode::Select) {
			mSynth->dehighlightAllModules();
            updateDragRect(event.getMousePos());
            mSynth->highlightModulesInRect(rectFromView(mDragRect));
			needsDisplay();
		}
		else if (mDragMode == DragMode::NewWire) {

			if (mSourceModule != nullptr) {

				mDragMousePos = event.getMousePos();
				needsDisplay();

				i32_t moduleCount = mSynth->moduleCount();
				for (i32_t moduleIndex = moduleCount - 1; moduleIndex >= 0; moduleIndex--) {

					auto synthModule = mSynth->moduleAtIndex(moduleIndex);
					if (synthModule != nullptr && synthModule != mSourceModule) {

						GrVec2d pos = posFromView(event.getMousePos());

						if (synthModule->hitInputConnector(pos, mHitTolerance, mSourceModule) == true) {
							setDestinationModule(synthModule);
							return;
						}

						if (synthModule->hit(pos, mHitTolerance) == true) {
							setDestinationModule(synthModule);
							return;
						}
					}
				}
				
				resetDestinationModule();
			}
		}
	}
}



void GrModularSynthView::handleMouseUp(const GrEvent &event) noexcept {
	
	if (mSynth != nullptr) {

		if (mDragMode == DragMode::Select) {
			mSynth->selectHighlightedModules();
			mSynth->dehighlightAllModules();
		}
		else if (mDragMode == DragMode::NewWire) {
			
			if (mDestinationModule != nullptr) {
				
				if (mDestinationModule->hasInputHit()) {

					GrSynthWire wireDescription(mSourceModule, mDestinationModule,
                                                mSourceModule->connectorHitIndex(),
                                                mDestinationModule->connectorHitIndex());

					if (mSynth->wireExists(&wireDescription) == false) {
						mSynth->removeWire(wireDescription.getDestination(), wireDescription.getDestinationConnectorIndex());
						mSynth->addWire(&wireDescription);
						mSynth->updateNetwork();
						checkEditor();
					}
				}
                else {
                    buildInputSelector(mSourceModule, mDestinationModule);
                }
			}
		}
	}


	mHitModule = nullptr;
	mHitWire = nullptr;
	
	resetSourceModule();
	resetDestinationModule();

	mDragMode = DragMode::Nothing;
	
	needsDisplay();
}




void GrModularSynthView::handleRightMouseUp(const GrEvent &event) noexcept {
	
	mHitModule = nullptr;
	mHitWire = nullptr;
	mDragMode = DragMode::Nothing;

	needsDisplay();
}



void GrModularSynthView::handleMouseEntered(const GrEvent &event) noexcept {
}



void GrModularSynthView::handleMouseExited(const GrEvent &event) noexcept {
}



void GrModularSynthView::handleMouseMoved(const GrEvent &event) noexcept {
}



void GrModularSynthView::handleKeyDown(const GrEvent &event) noexcept {
	
	if (event.isSingleKeyChar()) {
		
		switch (event.getKeyChar()) {

			case GrKeyCode::Backspace:
			case GrKeyCode::Delete:
				removeSelectedModules();
				break;

			case '+':
				zoom(2.0f);
				break;
				
			case '-':
				zoom(0.5f);
				break;

            case 'd':
                deselectAllModules();
                break;
                
			case 'f':
				zoomSelectedModules();
				break;
				
			default:
				break;
		}
	}
}



void GrModularSynthView::geometryChanged() noexcept {

	r64_t w = mRange.width() / width();
	r64_t h = mRange.height() / height();
	r64_t range = mRange.width() / w * h;
	r64_t cx = mRange.centerX();

	mRange.mMinX = cx - range / 2;
	mRange.mMaxX = cx + range / 2;
	
	needsDisplay();
}



void GrModularSynthView::setSynth(GrModularSynth *synth) noexcept {

	if (synth != mSynth) {
        GR_RELEASE(mSynth);
		GR_RETAIN(synth);
		mSynth = synth;
		needsDisplay();
	}
}



bool GrModularSynthView::setDestinationModule(GrSynthModule *synthModule) noexcept {
	
	if (synthModule != nullptr && synthModule != mDestinationModule) {
		mDestinationModule = synthModule;
		needsDisplay();
		return true;
	}
    else {
        return false;
    }
}



bool GrModularSynthView::resetSourceModule() noexcept {
	
	if (mSourceModule != nullptr) {
		mSourceModule->resetConnectorHitIndex();
		mSourceModule = nullptr;
		needsDisplay();
		return true;
	}
    else {
        return false;
    }
}



bool GrModularSynthView::resetDestinationModule() noexcept {

	if (mDestinationModule != nullptr) {
		mDestinationModule->resetConnectorHitIndex();
		mDestinationModule = nullptr;
		needsDisplay();
		return true;
	}
    else {
        return false;
    }
}



bool GrModularSynthView::getWireBezier(GrSynthWire *wire, GrBezier &outBezier) const noexcept {
	
    if (wire != nullptr) {
        return wire->getBezier(outBezier);
	}
    else {
        return false;
    }
}



void GrModularSynthView::drawWires(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept {

    if (mSynth != nullptr) {

        gc.save();

        for (auto &wire : mSynth->mWires) {
    
			GrSynthModule *source = wire->getSource();
			GrSynthModule *destination = wire->getDestination();
		
			if (source != nullptr && destination != nullptr) {

				GrBezier bezier;
				if (getWireBezier(wire, bezier) == true) {
				
					bool highlighted = mHighlightMode ? source->isHighlighted() || source->isSelected() : true;
                    if (wire == mEditWire) {
                        highlighted = true;
                    }
						
					GrVec2d center = bezier.sample(0.5f);
					
					r32_t strokeWidth = getWireStrokeWidth();
				
					GrRGB color = wire->getColor();
					color.setBlend(mBGColor, mWireDim);
                    if (highlighted == false) {
                        color.setBlend(mBGColor, mDimFactor);
                    }

                    if (wire->isMuted()) {
                        gc.setStrokeDash(strokeWidth * 0.5f, strokeWidth * 2);
                    }
                    else {
                        gc.setStrokeSolid();
                    }

                    gc.setDrawColor(color);
                    gc.setStrokeJoinStyle(GrStrokeJoinStyle::Round);
                    gc.setStrokeCapStyle(GrStrokeCapStyle::Round);
                    gc.setStrokeWidth(strokeWidth);
                    gc.strokeBezier(bezier);
						

					// Edit Point

					if (wire == mEditWire) {
                        gc.setFillColor(mFGColor);
                        gc.fillCircle(center, strokeWidth * 2.0f);
					}

                    gc.setFillColor(color);
                    gc.fillCircle(center, strokeWidth * 1.4f);
                    gc.setFillColor(mBGColor);
                    gc.fillCircle(center, strokeWidth * 0.7f);
				}
			}
		}

        gc.restore();
	}
}



void GrModularSynthView::drawNewWire(GrGraphicContext &gc, const GrVec2d &pos) noexcept {
	
	if (mSourceModule != nullptr) {

        gc.save();

		GrRGB color = mSourceModule->color();

        gc.setStrokeColor(color);
        gc.setStrokeSolid();
        gc.setStrokeWidth(getWireStrokeWidth());
        gc.setStrokeJoinStyle(GrStrokeJoinStyle::Round);
        gc.setStrokeCapStyle(GrStrokeCapStyle::Round);
        gc.strokeLine(mSourceModule->hitConnectorPos(), pos);

        gc.restore();
	}
}



void GrModularSynthView::drawModules(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept {
	
	if (mSynth != nullptr) {
        for (auto &synthModule : mSynth->mModules) {
            if (synthModule != nullptr) {
                synthModule->draw(this, gc, mHighlightMode);
            }
        }
	}
}



/**
 *  @brief Draw the input selector as an semitransparent overlay.
 */
void GrModularSynthView::drawInputSelector(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept {
    
    auto synthModule = mInputSelector.destinationModule();
    if (synthModule == nullptr) {
        return;
    }

    mInputSelector.mPos = posToView(synthModule->pos());
    
    
    gc.save();
    gc.translate(mInputSelector.mPos);
    
    r32_t padding = 3.0f;
    r32_t alpha = 0.9f;
    r32_t cornerRadius = GrApp::defaultCornerRadius();
    
    i32_t componentCount = mInputSelector.componentCount();
    

    // Compute widths and height
    
    r32_t textWidth1 = 0.0f;
    r32_t textWidth2 = 0.0f;
    r32_t textHeight = 0.0f;
    
    GrFont *usedFont = this->font();
    
    for (i32_t i = 0; i < componentCount; i++) {
        
        auto component = mInputSelector.componentAtIndex(i);
        if (component != nullptr) {
            GrRectd bounds = gc.textBounds(component->connectorNameUtf8(), usedFont);
            textWidth1 = GR_MAX(textWidth1, bounds.mWidth);
            textHeight = GR_MAX(textHeight, bounds.mHeight);
            
            auto synthModule = component->connectedModule();
            if (synthModule != nullptr) {
                bounds = gc.textBounds(synthModule->typeName(), usedFont);
                textWidth2 = GR_MAX(textWidth2, bounds.mWidth);
                textHeight = GR_MAX(textHeight, bounds.mHeight);
            }
        }
    }


    //

    r32_t textRectWidth1 = ceilf(textWidth1 + padding * 2);
    GR_CLAMP_MIN(textRectWidth1, 80.0f);
    r32_t textRectWidth2 = ceilf(textWidth2 + padding * 2);
    GR_CLAMP_MIN(textRectWidth2, 80.0f);

    r32_t lineHeight = std::ceil(textHeight + padding * 2);
    r32_t connectorColumnWidth = lineHeight + padding * 2;
    r32_t connectorRadius = std::ceil(textHeight) / 2;
    mInputSelector.setConnectorRadius(connectorRadius);
    
    r32_t width = textRectWidth1 + textRectWidth2 + padding * 2 + connectorColumnWidth;
    r32_t height = componentCount * lineHeight;

    GrRectd rect(-width / 2, -height / 2, width, height);
    GrRectd frame = rect;
    frame.expand(4);
    GrLined separator(rect.mX, rect.mY + lineHeight, rect.x2(), rect.mY + lineHeight);
    

    // Draw box

    gc.setFillColor(mBGColor, alpha);
    gc.fillRoundRect(frame, cornerRadius);
    gc.setStrokeColor(mFGColor, alpha);
    gc.setStrokeWidth(1.0f);
    gc.strokeRoundRect(frame, cornerRadius);


    // Draw lines

    GrRectd textRect1(rect.mX + padding, rect.mY, textWidth1, lineHeight);
    GrRectd connectorRect(rect.mX + textRectWidth1, rect.mY, connectorColumnWidth, lineHeight);
    GrRectd textRect2(connectorRect.x2() + padding, rect.mY, textWidth2, lineHeight);

    for (i32_t i = 0; i < mInputSelector.componentCount(); i++) {
        
        if (i > 0) {
            gc.setStrokeColor(mFGColor, alpha / 2);
            gc.setStrokeWidth(1.0f);
            gc.strokeLine(separator);
            separator.translate(0, lineHeight);
        }

        auto component = mInputSelector.componentAtIndex(i);
        if (component != nullptr) {

            r32_t lineAlpha = component->isEnabled() ? alpha : alpha / 2.5;

            GrVec2d connectorCenter = connectorRect.center();
            component->setConnectorCenter(connectorCenter);

            gc.drawTextInRect(component->connectorNameUtf8(), textRect1, GrAlignment::Left, usedFont, mFGColor, lineAlpha);
            
            if (component->hasConnectedModule()) {
                auto connectedModule = component->connectedModule();
                
                gc.drawTextInRect(connectedModule->typeName(), textRect2, GrAlignment::Left, usedFont, mFGColor, lineAlpha);

                GrRGB color = connectedModule->color();
                gc.setFillColor(color, lineAlpha);
                gc.fillCircle(connectorCenter, connectorRadius);
            }
            else {
                gc.setStrokeColor(mFGColor, lineAlpha);
                gc.setStrokeWidth(1.0f);
                gc.strokeCircle(connectorCenter, connectorRadius);
            }

            textRect1.moveDown();
            textRect2.moveDown();
            connectorRect.moveDown();
        }
    }

    gc.restore();
}



GrSynthWire *GrModularSynthView::getWireAtPos(const GrVec2d pos, r32_t tolerance) noexcept {

	GrSynthWire *hitWire = nullptr;

	if (mSynth != nullptr) {

		GrVec2d posInViewport = posFromView(pos);
		i32_t wireCount = mSynth->wireCount();

        for (i32_t i = wireCount - 1; i >= 0; i--) {
            auto wire = mSynth->wireAtIndex(i);

            if (wire != nullptr) {
                r32_t distance;
        
                if (wire->hit(posInViewport, tolerance, &distance)) {
					tolerance = distance;
					hitWire = wire;
				}
			}
		}
	}
	
	return hitWire;
}



GrSynthWire *GrModularSynthView::getWireCenterAtViewPos(const GrVec2d pos, r32_t radius) noexcept {
	
	if (mSynth != nullptr) {
		
        GrVec2d posInViewport = posFromView(pos);
		i32_t wireCount = mSynth->wireCount();
		for (i32_t i = wireCount - 1; i >= 0; i--) {
			
            auto wire = mSynth->wireAtIndex(i);
			if (wire != nullptr) {
				if (wire->hitCenter(posInViewport, radius)) {
					return wire;
				}
			}
		}
	}
	
	return nullptr;
}



void GrModularSynthView::buildInputSelector(GrSynthModule *sourceModule, GrSynthModule *destinationModule) noexcept {
	
	if (sourceModule != nullptr && destinationModule != nullptr) {

		auto sourceConnector = sourceModule->hitConnector();
		if (sourceConnector != nullptr) {

			i32_t inputCount = destinationModule->inputCount();
			i32_t connectorCount = destinationModule->connectorCount();
		
			mInputSelector.clear();
			mInputSelector.setDestinationModule(destinationModule);

			for (i32_t connectorIndex = 0; connectorIndex < connectorCount; connectorIndex++) {
				auto connector = destinationModule->connectorPtrAtIndex(connectorIndex);
				if (connector != nullptr) {
					if (connector->isInput()) {
						mInputSelector.add(sourceConnector, connector, destinationModule->connectedInputModule(connectorIndex));
					}
				}
			}
		
            mInputSelectFlag = inputCount > 0;
		}
	}
}



void GrModularSynthView::deselectAllModules() noexcept {
    
    if (mSynth != nullptr) {
        mSynth->deselectAllModules();
        needsDisplay();
    }
}



void GrModularSynthView::zoomSelectedModules() noexcept {
	
	if (mSynth != nullptr && width() > 0.0f && height() > 0.0f) {

        i32_t n = 0;
		GrRangeRectd newRange(DBL_MAX, -DBL_MAX, DBL_MAX, -DBL_MAX);
		
        for (auto &m : mSynth->mModules) {
			if (m->isSelected()) {
				GrRectd rect = m->rect();
				newRange.add(rect);
				n++;
			}
		}

		if (n > 0) {
			newRange.adjustUniform(width(), height());
			newRange.zoom(0.9f);
			mRange = newRange;
			needsDisplay();
		}
        else {
            fitToView();
        }
	}
}



void GrModularSynthView::fitToView() noexcept {
	
	if (mSynth != nullptr && width() > 0.0f && height() > 0.0f) {
		
		i32_t n = 0;
		GrRangeRectd newRange(DBL_MAX, -DBL_MAX, DBL_MAX, -DBL_MAX);
		
        for (auto &m : mSynth->mModules) {
			GrRectd rect = m->rect();
			newRange.add(rect);
			n++;
		}

		if (n > 0) {
			newRange.adjustUniform(width(), height());
			newRange.zoom(0.9f);
			mRange = newRange;
			needsDisplay();
		}
	}
}



void GrModularSynthView::removeSelectedModules() noexcept {

	if (mSynth != nullptr) {
		
		if (mEditModule != nullptr) {
			if (mEditModule->isSelected()) {
				mEditModule->emptyingEditor();
			}
		}

        mHitModule = nullptr;
        mHitWire = nullptr;
        mSourceModule = nullptr;
        mSourceOutputConnector = nullptr;
        mDestinationModule = nullptr;
        mEditModule = nullptr;
        mEditConnector = nullptr;
        mEditWire = nullptr;
        mDragMode = DragMode::Nothing;
        mInputSelectFlag = false;
        mHighlightMode = false;

		if (mSynth->removeSelectedModules() > 0) {
			checkEditor();
			needsDisplay();
		}
	}
}



void GrModularSynthView::alignModules(i32_t mode) noexcept {

    // Todo: Check!
    
    if (mSynth != nullptr) {
        
        GrRectd bounds;
        i32_t n = 0;
        r64_t totalModulWidth = 0.0;

        for (auto &synthModule : mSynth->mModules) {
            if (synthModule->isSelected()) {
                if (n == 0) {
                    bounds = synthModule->rect();
                }
                else {
                    bounds += synthModule->rect();
                }
                totalModulWidth += synthModule->width();
                n++;
            }
        }
        
        if (n > 1) {

            std::vector<GrSynthModule *>synthModulePtrs;
            synthModulePtrs.reserve(n);

            for (auto &synthModule : mSynth->mModules) {
                if (synthModule->isSelected()) {
                    synthModulePtrs.push_back(synthModule);
                }
            }

            std::sort(synthModulePtrs.begin(), synthModulePtrs.end(), GrSynthModule::compareMinX);

            r64_t gap = (bounds.width() - totalModulWidth) / (n - 1);
            r64_t minX = bounds.x();
            
            for (auto synthModule : synthModulePtrs) {
                synthModule->setMinX(minX);
                minX += synthModule->width() + gap;
            }
            
            needsDisplay();
        }
    }
}



void GrModularSynthView::checkEditor() noexcept {
	
	void *ptrTable[3] = { mEditModule, mEditConnector, mEditWire };

	bool hasPart = false;
	if (mSynth != nullptr) {
		for (i32_t i = 0; i < 3; i++) {
			if (mSynth->isPartOfSynth(ptrTable[i])) {
				hasPart = true;
				break;
			}
		}
	}

	if (hasPart == false) {
        auto scrollView = mSynth->getEditorScrollView();
        if (scrollView != nullptr) {
			scrollView->setContentView(nullptr);
		}

		mEditWire = nullptr;
		mEditModule = nullptr;
		mEditConnector = nullptr;
	}

	if (mEditModule != nullptr) {
        auto editorView = mEditModule->editorView();
        if (editorView != nullptr) {
			((GrSynthEditor *)editorView)->updateEditorView();
		}
	}
}



void GrModularSynthView::editSynth() noexcept {

    if (mSynth != nullptr) {

        mEditWire = nullptr;
        mEditModule = nullptr;
        mEditConnector = nullptr;

        auto scrollView = mSynth->getEditorScrollView();
        if (scrollView != nullptr) {
            scrollView->setContentView((GrView *)(mSynth->editorView()));
        }
    }
}



void GrModularSynthView::editModule(GrSynthModule *synthModule) noexcept {

    static GrBezierValueCurveView *bvcv = nullptr;
    
	if (mSynth != nullptr) {

        auto scrollView = mSynth->getEditorScrollView();
        if (scrollView != nullptr) {
		
            if (synthModule != nullptr) {
				scrollView->setContentView(synthModule->editorView());
				synthModule->setInstrumentView((GrView *)this);
			}
			else {
				scrollView->setContentView(nullptr);
			}
			
            mEditWire = nullptr;
			mEditModule = synthModule;
			mEditConnector = nullptr;
		}

        auto extraView = mSynth->getEditorExtraView();
        if (extraView != nullptr) {
            extraView->add(mSynth->editorView());
            if (synthModule != nullptr) {
                if (bvcv == nullptr) {
                    GrBezierValueCurve *vc = new GrBezierValueCurve();
                    vc->addPoint(0, 0, -1, 0, 1, 0, GrBezier::PointType::Linear);
                    vc->addPoint(10, 0, -1, 0, 1, 0, GrBezier::PointType::Linear);
                    bvcv = new GrBezierValueCurveView(GrRectd());
                    bvcv->setBezierValueCurve(vc);
                    extraView->addComponent(bvcv);
                    bvcv->setEdgeAligned();
                }
            }
        }
	}
}



void GrModularSynthView::editModuleConnector(GrSynthConnector *connector) noexcept {
	
	if (mSynth != nullptr) {

		auto scrollView = mSynth->getEditorScrollView();
		if (scrollView != nullptr) {
			
			if (connector != nullptr) {
				
				scrollView->setContentView(connector->editorView());
				
				auto editor = (GrSynthEditor *)connector->editorView();
				if (editor != nullptr) {
					editor->setTitle(connector->name());
				}
			}

			mEditConnector = connector;
			mEditModule = nullptr;
			mEditWire = nullptr;
		}
	}
}



void GrModularSynthView::editWire(GrSynthWire *wire) noexcept {
	
	if (mSynth != nullptr) {
		
		auto scrollView = mSynth->getEditorScrollView();
		if (scrollView != nullptr) {
		
			scrollView->setContentView(wire->getEditorView());
			wire->setInstrumentView((GrView *)this);

			mEditWire = wire;
			mEditModule = nullptr;
			mEditConnector = nullptr;
		}
	}
}



/*
 *	GrModularSynthInputComponent
 *
 ********************************************************************************/


const char *GrModularSynthInputComponent::connectorNameUtf8() const noexcept {

	return mConnector != nullptr ? mConnector->mName.utf8() : "";
}



i32_t GrModularSynthInputComponent::connectorIndex() const noexcept {

	return mConnector != nullptr ? mConnector->index() : -1;
}




const char *GrModularSynthInputComponent::connectedModuleNameUtf8() const noexcept {

    return mConnectedModule != nullptr ? mConnectedModule->nameUtf8() : "";
}



const char *GrModularSynthInputComponent::connectedModuleTypeName() const noexcept {

    return mConnectedModule != nullptr ? mConnectedModule->typeName() : "";
}



GrRGB GrModularSynthInputComponent::connectedModuleColor() const noexcept {

	return mConnectedModule != nullptr ? mConnectedModule->color() : GrRGB();
}



void GrModularSynthInputComponent::setConnector(GrSynthConnector *connector) noexcept {
	
	mConnector = connector;
}



void GrModularSynthInputComponent::setConnectedModule(GrSynthModule *synthModule) noexcept {
	
    mConnectedModule = synthModule;
}



/*
 *	GrModularSynthInputSelector
 *
 ********************************************************************************/



GrModularSynthInputSelector::GrModularSynthInputSelector() noexcept {
	
    mComponents.reserve(16);
}



GrModularSynthInputSelector::~GrModularSynthInputSelector() noexcept {
}




GrModularSynthInputComponent *GrModularSynthInputSelector::componentAtIndex(i32_t index) noexcept {

    if (index >= 0 && index < mComponents.size()) {
        return &mComponents[index];
    }
    else {
        return nullptr;
    }
}


GrSynthConnector *GrModularSynthInputSelector::connectorAtIndex(i32_t index) noexcept {
    
    auto component = componentAtIndex(index);
    if (component != nullptr) {
        return component->connector();
    }
    else {
        return nullptr;
    }
}



GrSynthConnector *GrModularSynthInputSelector::selectedConnector() noexcept {

    return connectorAtIndex(mSelectedComponentIndex);
}




bool GrModularSynthInputSelector::add(GrSynthConnector *sourceConnector, GrSynthConnector *destinationConnector, GrSynthModule *synthModule) noexcept {

	bool result = false;

    try {

        if (sourceConnector != nullptr && destinationConnector != nullptr) {

            GrModularSynthInputComponent component;
            component.setConnector(destinationConnector);
            component.setConnectedModule(synthModule);
            component.setEnabled(destinationConnector->canConnectWithSource(sourceConnector));
            mComponents.push_back(component);
            
            result = true;
        }
    }
    catch (const std::exception &e) {
        // Todo: Message!
    }
	
	return result;
}



bool GrModularSynthInputSelector::handleMouseClick(const GrVec2d &pos) noexcept {

	bool result = false;
	mSelectedComponentIndex = -1;
    
    GrVec2d relativePos = pos - mPos;
	for (i32_t i = 0; i < componentCount(); i++) {
		
        auto component = componentAtIndex(i);
		if (component != nullptr) {
            
			GrVec2d connectorCenter = component->connectorCenter();
			if (relativePos.distance(connectorCenter) < connectorRadius() + 2) {
				mSelectedComponentIndex = i;
				mDestinationConnectorIndex = component->connectorIndex();
				result = true;
			}
		}
	}
	
	return result;
}



/*
 *	Context menu
 *
 ********************************************************************************/



GrMenu *GrModularSynthView::buildContextMenu() noexcept {
	
	auto menu = new GrMenu();
	
	menu->setAction(_menuAction, this);
	
	auto subMenu = menu->addSubMenu("Oscillators");
	subMenu->setAction(_menuAction, this);
	subMenu->addItem("OSC", MENU_ITEM_ADD_OSC_WAVE);
	subMenu->addItem("Grain", MENU_ITEM_ADD_OSC_GRAIN);
	subMenu->addItem("Noise", MENU_ITEM_ADD_OSC_NOISE);
	subMenu->addItem("Wavetable", MENU_ITEM_ADD_OSC_WAVETABLE);
	subMenu->addItem("Sampler", MENU_ITEM_ADD_OSC_SAMPLER);
	subMenu->addItem("Ensemble", MENU_ITEM_ADD_OSC_ENSEMBLE);

	subMenu = menu->addSubMenu("Basic");
	subMenu->setAction(_menuAction, this);
	subMenu->addItem("Amp", MENU_ITEM_ADD_AMP);
	subMenu->addSeparator();
	subMenu->addItem("Filter", MENU_ITEM_ADD_FILTER);
	subMenu->addItem("Formant Filter", MENU_ITEM_ADD_FORMANT_FILTER);
	subMenu->addItem("FFT Filter", MENU_ITEM_ADD_FFT_FILTER);
	subMenu->addSeparator();
	subMenu->addItem("ADSR", MENU_ITEM_ADD_ADSR);
	subMenu->addItem("Envelope", MENU_ITEM_ADD_ENV);
	subMenu->addSeparator();
	subMenu->addItem("LFO", MENU_ITEM_ADD_LFO);
	subMenu->addItem("Tracking Curve", MENU_ITEM_ADD_TRACKING_CURVE);
	subMenu->addItem("Random", MENU_ITEM_ADD_RANDOM);
	
	subMenu = menu->addSubMenu("Effects");
	subMenu->setAction(_menuAction, this);
	subMenu->addItem("Modulation", MENU_ITEM_ADD_MODULATION);
	subMenu->addItem("Convolver", MENU_ITEM_ADD_CONVOLVER);

	subMenu = menu->addSubMenu("Mix");
	subMenu->setAction(_menuAction, this);
	subMenu->addItem("Main Mixer", MENU_ITEM_ADD_MAIN_MIXER);
	subMenu->addItem("Mixer", MENU_ITEM_ADD_MIXER);
	subMenu->addItem("Blender", MENU_ITEM_ADD_BLENDER);
	subMenu->addItem("Combine", MENU_ITEM_ADD_COMBINE);

    subMenu = menu->addSubMenu("Tools");
    subMenu->setAction(_menuAction, this);
    subMenu->addItem("Text", MENU_ITEM_ADD_TEXT);

    menu->addSeparator();

    subMenu = menu->addSubMenu("Patches");
	subMenu->setAction(_menuAction, this);
	subMenu->addItem("Single OSC Synth", MENU_ITEM_ADD_SYNTH_ONE_OSC);
    subMenu->addItem("Basic Synth with Convolver", MENU_ITEM_ADD_SYNTH_CONVOLVER);

    subMenu = menu->addSubMenu("Align");
    subMenu->setAction(_menuAction, this);
    subMenu->addItem("Horizontal", MENU_ITEM_ALIGN_HORIZONTAL_DISTRIBUTED);
    subMenu->addItem("Horizontal distributed", MENU_ITEM_ALIGN_HORIZONTAL_DISTRIBUTED);

    
	menu->addSeparator();

	menu->addItem("Load ...", MENU_ITEM_LOAD);
	menu->addItem("Save", MENU_ITEM_SAVE);
	menu->addItem("Save as ...", MENU_ITEM_SAVE_AS);
    menu->addItem("Save view to PDF ...", MENU_ITEM_SAVE_VIEW_TO_PDF);

	return menu;
}



GrMenu *GrModularSynthView::buildWireContextMenu() noexcept {

	auto menu = new GrMenu();

	menu->setAction(_wireMenuAction, this);

	menu->addItem("Mute", MENU_ITEM_MUTE_WIRE);
	menu->addItem("Lock", MENU_ITEM_LOCK_WIRE);
	menu->addItem("Remove", MENU_ITEM_REMOVE_WIRE);

	return menu;
}



void GrModularSynthView::_menuAction(GrMenu *menu, i32_t tag, void *infoPtr) noexcept {
	
    if (infoPtr == nullptr) {
        return;
    }
	
	auto view = (GrModularSynthView *)infoPtr;
	auto synth = view->mSynth;

	bool needsDisplayFlag = false;
	
	
	GrModularSynth::ModuleType moduleType = GrModularSynth::ModuleType::Unknown;
	GrSynthModule *synthModule = nullptr;
	
	switch (tag) {
		case MENU_ITEM_ADD_OSC_WAVE: moduleType = GrModularSynth::ModuleType::OSC; break;
		case MENU_ITEM_ADD_OSC_GRAIN: moduleType = GrModularSynth::ModuleType::Grain; break;
		case MENU_ITEM_ADD_OSC_NOISE: moduleType = GrModularSynth::ModuleType::Noise; break;
		case MENU_ITEM_ADD_OSC_WAVETABLE: moduleType = GrModularSynth::ModuleType::Wavetable; break;
		case MENU_ITEM_ADD_OSC_SAMPLER: moduleType = GrModularSynth::ModuleType::Sampler; break;
		case MENU_ITEM_ADD_OSC_ENSEMBLE: moduleType = GrModularSynth::ModuleType::Ensemble; break;
		case MENU_ITEM_ADD_AMP: moduleType = GrModularSynth::ModuleType::Amp; break;
		case MENU_ITEM_ADD_FILTER: moduleType = GrModularSynth::ModuleType::Filter; break;
		case MENU_ITEM_ADD_FORMANT_FILTER: moduleType = GrModularSynth::ModuleType::FormantFilter; break;
		case MENU_ITEM_ADD_FFT_FILTER: moduleType = GrModularSynth::ModuleType::FFTFilter; break;
		case MENU_ITEM_ADD_ADSR: moduleType = GrModularSynth::ModuleType::ADSR; break;
		case MENU_ITEM_ADD_ENV: moduleType = GrModularSynth::ModuleType::Env; break;
		case MENU_ITEM_ADD_LFO: moduleType = GrModularSynth::ModuleType::LFO; break;
		case MENU_ITEM_ADD_TRACKING_CURVE: moduleType = GrModularSynth::ModuleType::TrackingCurve; break;
		case MENU_ITEM_ADD_MODULATION: moduleType = GrModularSynth::ModuleType::Modulation; break;
		case MENU_ITEM_ADD_CONVOLVER: moduleType = GrModularSynth::ModuleType::Convolver; break;
		case MENU_ITEM_ADD_RANDOM: moduleType = GrModularSynth::ModuleType::Random; break;
		case MENU_ITEM_ADD_MAIN_MIXER: moduleType = GrModularSynth::ModuleType::MainMixer; break;
		case MENU_ITEM_ADD_MIXER: moduleType = GrModularSynth::ModuleType::Mixer; break;
		case MENU_ITEM_ADD_BLENDER: moduleType = GrModularSynth::ModuleType::Blender; break;
		case MENU_ITEM_ADD_COMBINE: moduleType = GrModularSynth::ModuleType::Combine; break;
        case MENU_ITEM_ADD_TEXT: moduleType = GrModularSynth::ModuleType::Text; break;

		case MENU_ITEM_ADD_SYNTH_ONE_OSC:
			{
				GrVec2d pos = view->posFromView(view->getMouseDownPos());
				GrSynthModule *osc = synth->addModule(GrModularSynth::ModuleType::OSC);
				osc->setParam("Wave", "2");
				osc->setPos(pos);
				GrSynthModule *filter = synth->addModule(GrModularSynth::ModuleType::Filter);
				pos.mY += 100;
				filter->setPos(pos);
				filter->setParam("Type", "1");
				filter->setParam("PitchA", "36");
				filter->setParam("PitchB", "60");
				filter->setParam("KeyTrackSwitch", "1");
				filter->setParam("KeyTrack", "20");
                filter->setParam("Mod1Switch", "1");
                filter->setParam("Mod1Amount", "100");
				GrSynthModule *amp = synth->addModule(GrModularSynth::ModuleType::Amp);
				pos.mY += 100;
				amp->setPos(pos);
				GrSynthModule *env = synth->addModule(GrModularSynth::ModuleType::ADSR);
				pos.mX -= 100;
				env->setPos(pos);
                GrSynthModule *mixer = synth->addModule(GrModularSynth::ModuleType::MainMixer);
				pos.mX += 100;
				pos.mY += 200;
				mixer->setPos(pos);
                GrSynthModule *lfo = synth->addModule(GrModularSynth::ModuleType::LFO);
                pos.mX -= 200;
                pos.mY -= 200;
                lfo->setPos(pos);

				synth->addWire(osc, filter, 7, 0);
				synth->addWire(filter, amp, 4, 0);
				synth->addWire(env, amp, 2, 1);
				synth->addWire(amp, mixer, 4, 0);
                synth->addWire(lfo, filter, 2, 1);
                osc->setParam("Transpose", "12");

				synth->updateNetwork();
				needsDisplayFlag = true;
			}
            break;

        case MENU_ITEM_ADD_SYNTH_CONVOLVER:
            {
                GrVec2d pos = view->posFromView(view->getMouseDownPos());
                GrSynthModule *osc = synth->addModule(GrModularSynth::ModuleType::OSC);
                osc->setParam("Wave", "2");
                osc->setPos(pos);
                GrSynthModule *amp = synth->addModule(GrModularSynth::ModuleType::Amp);
                pos.mY += 100;
                amp->setPos(pos);
                GrSynthModule *env = synth->addModule(GrModularSynth::ModuleType::ADSR);
                pos.mX -= 100;
                env->setPos(pos);
                GrSynthModule *mixer = synth->addModule(GrModularSynth::ModuleType::MainMixer);
                pos.mX += 100;
                pos.mY += 200;
                mixer->setPos(pos);
                mixer->setParam("Level2", "100");
                mixer->setParam("Level3", "50");
                GrSynthModule *convolver = synth->addModule(GrModularSynth::ModuleType::Convolver);
                pos.mX += 200;
                pos.mY -= 200;
                convolver->setPos(pos);

                synth->addWire(osc, amp, 7, 0);
                synth->addWire(env, amp, 2, 1);
                synth->addWire(amp, mixer, 4, 0);
                synth->addWire(amp, convolver, 3, 0);
                synth->addWire(convolver, mixer, 3, 2);
                synth->addWire(amp, convolver, 4, 0);

                synth->updateNetwork();
                needsDisplayFlag = true;
            }
            break;
            
        case MENU_ITEM_ALIGN_HORIZONTAL:
        case MENU_ITEM_ALIGN_HORIZONTAL_DISTRIBUTED:
            view->alignModules(tag - MENU_ITEM_ALIGN_HORIZONTAL);
            break;

		case MENU_ITEM_LOAD:
			view->editModule(nullptr);
			synth->loadFromFile();
			view->fitToView();
			break;

		case MENU_ITEM_SAVE:
			synth->saveToFile();
			break;

		case MENU_ITEM_SAVE_AS:
			synth->saveToFileAs();
			break;
            
        case MENU_ITEM_SAVE_VIEW_TO_PDF:
            view->savePDF(GrApp::desktopDirPath() + "/test.pdf");
            break;
	}
	
	if (moduleType != GrModularSynth::ModuleType::Unknown) {
		synthModule = synth->addModule(moduleType);
	}

	if (synthModule != nullptr) {
		synthModule->setPos(view->posFromView(view->getMouseDownPos()));
		synth->deselectAllModules();
		synthModule->select();
		view->editModule(synthModule);
		needsDisplayFlag = true;
	}
	
	if (needsDisplayFlag == true) {
		view->needsDisplay();
	}
}



void GrModularSynthView::_wireMenuAction(GrMenu *menu, i32_t tag, void *infoPtr) noexcept {
	
    if (infoPtr == nullptr) {
        return;
    }
	
	auto view = (GrModularSynthView *)infoPtr;
	auto synth = view->mSynth;
	auto wire = view->mHitWire;
	
	bool needsDisplayFlag = false;
	
	switch (tag) {
		case MENU_ITEM_MUTE_WIRE:
			if (wire != nullptr) {
				wire->toggleMute();
				needsDisplayFlag = true;
			}
			break;

		case MENU_ITEM_LOCK_WIRE:
			if (wire != nullptr) {
				wire->toggleLock();
				needsDisplayFlag = true;
			}
			break;

		case MENU_ITEM_REMOVE_WIRE:
			if (synth != nullptr && wire != nullptr) {
				synth->removeWire(wire);
				needsDisplayFlag = true;
			}
			break;
	}
	
	if (needsDisplayFlag == true) {
		view->needsDisplay();
	}
}

