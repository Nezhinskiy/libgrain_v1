//
//  GrBezierValueCurve.cpp
//  GrLib
//
//  Created by Roald Christesen on 18.09.19.
//  Copyright (c) 2019 Roald Christesen. All rights reserved.
//

#include "GrBezierValueCurve.h"
#include "GrMath.h"
#include "GrBezier.h"
#include "GrApp.h"
#include "GrLUT1.h"
#include "GrFile.h"
#include "GrViewport.h"

#include <new> // Include this header for placement new



bool GrBezierValueCurvePoint::setPointType(GrBezier::PointType pointType) noexcept {
	
	bool changed = false;
	
	if (pointType != mPointType) {

		changed = true;

		if (pointType == GrBezier::PointType::Linear) {
		}
		else if (pointType == GrBezier::PointType::Corner) {
			if (mPointType == GrBezier::PointType::Linear ||
				mPointType == GrBezier::PointType::Right ||
				mPointType == GrBezier::PointType::Left) {
				mLeft.set(-1, 0);	// TODO:
				mRight.set(1, 0);
			}
		}
		else if (pointType == GrBezier::PointType::Smooth1) {
			if (mPointType == GrBezier::PointType::Linear ||
				mPointType == GrBezier::PointType::Corner ||
				mPointType == GrBezier::PointType::Right ||
				mPointType == GrBezier::PointType::Left) {
				mLeft.set(-1, 0);	// TODO:
				mRight.set(1, 0);
			}
		}
		else if (pointType == GrBezier::PointType::Smooth2) {
			if (mPointType == GrBezier::PointType::Linear ||
				mPointType == GrBezier::PointType::Corner ||
				mPointType == GrBezier::PointType::Right ||
				mPointType == GrBezier::PointType::Left) {
				mLeft.set(-1, 0);	// TODO:
				mRight.set(1, 0);
			}
			else if (mPointType == GrBezier::PointType::Smooth1) {
				mLeft = (mLeft - mRight) / 2;
				mRight = -mLeft;
			}
		}
		else if (pointType == GrBezier::PointType::Right) {
		}
		else if (pointType == GrBezier::PointType::Left) {
		}
		
		mPointType = pointType;
	}
	
	if (changed)
		mBezierValueCurve->mustUpdate();
		
	return changed;
}



r64_t GrBezierValueCurvePoint::leftDistance() const noexcept {

	return hasLeftControl() ? (mLeftPos - mPos).length() : 0;
}



r64_t GrBezierValueCurvePoint::rightDistance() const noexcept {
	
	return hasRightControl() ? (mRight - mPos).length() : 0;
}


bool GrBezierValueCurvePoint::hasVisibleControlPoints() const noexcept {

    return
        mPointType == GrBezier::PointType::Corner ||
        mPointType == GrBezier::PointType::Smooth1 ||
        mPointType == GrBezier::PointType::Smooth2;
}



bool GrBezierValueCurvePoint::hasLeftControl() const noexcept {

    return
        mPointType == GrBezier::PointType::Corner ||
        mPointType == GrBezier::PointType::Smooth1 ||
        mPointType == GrBezier::PointType::Smooth2;
}



bool GrBezierValueCurvePoint::hasRightControl() const noexcept {

    return
        mPointType == GrBezier::PointType::Corner ||
        mPointType == GrBezier::PointType::Smooth1 ||
        mPointType == GrBezier::PointType::Smooth2;
}



bool GrBezierValueCurvePoint::usesLeftControl() const noexcept {

    return
        mPointType == GrBezier::PointType::Corner ||
        mPointType == GrBezier::PointType::Smooth1 ||
        mPointType == GrBezier::PointType::Smooth2 ||
        mPointType == GrBezier::PointType::Left;
}



bool GrBezierValueCurvePoint::usesRightControl() const noexcept {

    return
        mPointType == GrBezier::PointType::Corner ||
        mPointType == GrBezier::PointType::Smooth1 ||
        mPointType == GrBezier::PointType::Smooth2 ||
        mPointType == GrBezier::PointType::Right;
}



bool GrBezierValueCurvePoint::isSmooth() const noexcept {

    return mPointType == GrBezier::PointType::Smooth1 || mPointType == GrBezier::PointType::Smooth2;
}



bool GrBezierValueCurvePoint::changeStatus(Status mask, bool flag) noexcept {
	
	Status oldStatus = mStatus;
	mStatus = (Status)(flag ? mStatus | mask : mStatus & ~mask);
	return mStatus != oldStatus;
}



void GrBezierValueCurvePoint::invertSelection() noexcept {

	mStatus = (Status)(mStatus & Status::Selected ? mStatus & ~Status::Selected : mStatus | Status::Selected);
}



bool GrBezierValueCurvePoint::setFixed(bool hFlag, bool vFlag) noexcept {
	
	bool changed = false;
	changed |= changeStatus(Status::FixedX, hFlag);
	changed |= changeStatus(Status::FixedY, vFlag);
	return changed;
}



void GrBezierValueCurvePoint::setPos(const GrVec2d &pos) noexcept {
 
    mPos = pos;
    curveMustUpdate();
}



void GrBezierValueCurvePoint::setX(r64_t x) noexcept {
    
    mPos.mX = x; curveMustUpdate();
}



void GrBezierValueCurvePoint::setY(r64_t y) noexcept {
    
    mPos.mY = y; curveMustUpdate();
}



void GrBezierValueCurvePoint::clampX(const r64_t min, const r64_t max) noexcept {

    mPos.clampX(min, max);
    curveMustUpdate();
}



void GrBezierValueCurvePoint::clampY(const r64_t min, const r64_t max) noexcept {

    mPos.clampY(min, max);
    curveMustUpdate();
}



void GrBezierValueCurvePoint::curveMustUpdate() const noexcept {
	
	if (mBezierValueCurve)
		mBezierValueCurve->mustUpdate();
}



i32_t _GrBezierValueCurvePoint_compare(const void *a, const void *b) {
	
	return ((GrBezierValueCurvePoint *)a)->compare((GrBezierValueCurvePoint *)b);
}



void GrBezierValueCurvePoint::remember() noexcept {
	
	mRememberedPos = mPos;
	mRememberedStatus = mStatus;
}



void GrBezierValueCurvePoint::backToRememberedStatus() noexcept {
	
	mStatus = mRememberedStatus;
}



void GrBezierValueCurvePoint::startMouseAction(GrBezierValueCurvePoint::Part part, const GrViewport &viewport) noexcept {
	
	GrVec2d posInViewport, leftInViewport, rightInViewport;
	posInViewport = viewport.posToView(mPos);
	leftInViewport = viewport.posToView(mLeftPos);
	rightInViewport = viewport.posToView(mRightPos);
}



GrBezierValueCurvePoint::Part GrBezierValueCurvePoint::hit(const GrViewport &viewport, const GrVec2d &pos, r64_t &minDistance) const noexcept {
	
	Part part = Part::None;
	
	GrVec2d posInView = viewport.posToView(mPos);
	r32_t distance = posInView.distance(pos);
    
	if (distance < minDistance) {
		part = Part::Point;
		minDistance = distance;
	}

	if (isSelected()) {
		if (hasLeftControl()) {
			GrVec2d leftInView = viewport.posToView(mLeftPos);
			r64_t leftDistance = leftInView.distance(posInView);
			if (leftDistance > 0) {
				distance = leftInView.distance(pos);
				if (distance < minDistance) {
					part = Part::Left;
					minDistance = distance;
				}
			}
		}

		if (hasRightControl()) {
			GrVec2d rightInView = viewport.posToView(mRightPos);
			r64_t rightDistance = rightInView.distance(posInView);
			if (rightDistance > 0) {
				distance = rightInView.distance(pos);
				if (distance < minDistance) {
					part = Part::Right;
					minDistance = distance;
				}
			}
		}
	}

	return part;
}



i32_t GrBezierValueCurvePoint::compare(const GrBezierValueCurvePoint *point) const noexcept {
	
	if (point) {
		if (mPos.mX > point->mPos.mX)
			return 1;
		if (mPos.mX < point->mPos.mX)
			return -1;
	}
	
	return 0;
}



void GrBezierValueCurvePoint::saveData(GrFile *file, i32_t fractionalDigits) {
	
	if (file && file->canWrite()) {

        file->writeClass("Point");
        file->writeLineInt32("Type", (i32_t)mPointType);
        if (mStatus != GrBezierValueCurvePoint::None) {
            file->writeLineInt32("Status", (i32_t)mStatus);
        }
        file->writeLineVec2("Pos", mPos, fractionalDigits);
        file->writeLineInt32("Flags", mStatus);
 
		switch (mPointType) {
			case GrBezier::PointType::Corner:
			case GrBezier::PointType::Smooth1:
			case GrBezier::PointType::Smooth2:
                file->writeLineVec2("Left", mLeft, fractionalDigits);
                file->writeLineVec2("Right", mRight, fractionalDigits);
				break;

			default:
				break;
		}
		
        file->writeClassEnd();
	}
}



gr_err_t GrBezierValueCurvePoint::fileReaderSetValue(GrFileReader *reader) noexcept {
   
    if (auto part = reader->lastPartFromStack()) {
        
        if (part->type() == GrFileReaderPart::VALUE) {
            if (part->param() ==  "Type") {
                mPointType = (GrBezier::PointType)part->value().int32();
            }
            else if (part->param() ==  "Status") {
                mStatus = (GrBezierValueCurvePoint::Status)part->value().int32();
            }
            else if (reader->prevPartIsArray()) {
                auto prevPart = reader->prevPart();
                if (prevPart->param() == "Pos") {
                    switch (part->valueCountOfArray()) {
                        case 1: mPos.mX = part->value().real64(); break;
                        case 2: mPos.mY = part->value().real64(); break;
                    }
                }
                else if (prevPart->param() == "Left") {
                    switch (part->valueCountOfArray()) {
                        case 1: mLeft.mX = part->value().real64(); break;
                        case 2: mLeft.mY = part->value().real64(); break;
                    }
                }
                else if (prevPart->param() == "Right") {
                    switch (part->valueCountOfArray()) {
                        case 1: mRight.mX = part->value().real64(); break;
                        case 2: mRight.mY = part->value().real64(); break;
                    }
                }
            }
            else {
                // TODO: Warning or error message!!!!
            }
        }
    }

    return Gr::SUCCESS;
}



GrBezierValueCurve::GrBezierValueCurve() noexcept {
	
    mPoints.reserve(16);
}



GrBezierValueCurve::GrBezierValueCurve(const GrBezierValueCurve &bezierValueCurve) noexcept : GrRefOb() {
	
	// TODO: Implement
}



GrBezierValueCurve::~GrBezierValueCurve() noexcept {
	
	delete mWeightedSamples;
}



bool GrBezierValueCurve::isValid() const noexcept {

    if (mMode == Mode::Envelope) {

        bool hasDecayBegin = false;
        
        for (auto &point : mPoints) {
            if (point.mStatus & GrBezierValueCurvePoint::Status::DecayBegin) {
                hasDecayBegin = true;
            }
        }
        
        if (!hasDecayBegin) {
            return false;
        }
    }

    return true;
}



i32_t GrBezierValueCurve::selectedPointsCount() const noexcept {
	
	i32_t n = 0;
	
    for (auto &point : mPoints) {
        if (point.isSelected()) {
            n++;
        }
	}
	
	return n;
}



i32_t GrBezierValueCurve::decayPointIndex() const noexcept {

    i32_t index = 0;

    for (auto &point : mPoints) {
        if (point.isDecayBegin()) {
            return index;
        }
        index++;
    }

    return -1;
}



void GrBezierValueCurve::rangeY(r64_t &outMinY, r64_t &outMaxY) const noexcept {
	
	outMinY = DBL_MAX;
	outMaxY = -DBL_MAX;
	
    for (auto &point : mPoints) {

		r64_t y = point.mPos.mY;
		if (y < outMinY)
			outMinY = y;
		if (y > outMaxY)
			outMaxY = y;
	}
}



const GrRectd GrBezierValueCurve::boundingBox(bool selectedOnly) const noexcept {
	
//	_update();	Todo: Is call to _update necessary?
	
	r64_t minX = DBL_MAX, minY = DBL_MAX, maxX = -DBL_MAX, maxY = -DBL_MAX;
	
    for (auto &point : mPoints) {
		if (!selectedOnly || point.isSelected()) {
			if (point.mPos.mX < minX) minX = point.mPos.mX;
			if (point.mPos.mX > maxX) maxX = point.mPos.mX;
			if (point.mPos.mY < minY) minY = point.mPos.mY;
			if (point.mPos.mY > maxY) maxY = point.mPos.mY;
		}
	}
	
	return GrRectd(minX, minY, maxX - minX, maxY - minY);
}



const GrBezierValueCurvePoint *GrBezierValueCurve::immutablePointAtIndex(i32_t index) const noexcept {

    return index >= 0 && index < mPoints.size() ? &mPoints[index] : nullptr;
}



GrBezierValueCurvePoint *GrBezierValueCurve::pointAtIndex(i32_t index) noexcept {

	return index >= 0 && index < mPoints.size() ? &mPoints[index] : nullptr;
}



GrBezierValueCurvePoint *GrBezierValueCurve::firstSelectedPoint() noexcept {
	
    for (auto &point : mPoints) {
        if (point.isSelected()) {
            return &point;
        }
	}
	
	return nullptr;
}



GrBezierValueCurvePoint *GrBezierValueCurve::decayBeginPoint() noexcept {
	
    for (auto &point : mPoints) {
		if (point.isDecayBegin())
			return &point;
	}
	
	return nullptr;
}



void GrBezierValueCurve::setLimits(r64_t minX, r64_t maxX, r64_t minY, r64_t maxY) noexcept {
	
	mLimitMinX = minX;
	mLimitMaxX = maxX;
	mLimitMinY = minY;
	mLimitMaxY = maxY;
}



i32_t GrBezierValueCurve::decayBeginIndex() const noexcept {
	
	i32_t index = 0;
    for (auto &point : mPoints) {
		if (point.isDecayBegin()) {
			return index;
		}
		index++;
	}
	
	return -1;
}



void GrBezierValueCurve::setDecayBeginIndex(i32_t decayBeginIndex) noexcept {
	
	i32_t index = 0;
    for (auto &point : mPoints) {
		point.changeStatus(GrBezierValueCurvePoint::Status::DecayBegin, index == decayBeginIndex);
		index++;
	}
}



void GrBezierValueCurve::selectAllPoints() noexcept {
	
    for (auto &point : mPoints) {
		point.select();
	}
}



void GrBezierValueCurve::deselectAllPoints() noexcept {
	
    for (auto &point : mPoints) {
		point.deselect();
	}
}



void GrBezierValueCurve::selectPointsInRect(const GrRectd &rect) noexcept {

    GrRectd selectionRect(rect);
    selectionRect.makePositiveSize();

    for (i32_t index = 0; index < length(); index++) {
        if (auto point = pointAtIndex(index)) {
            if (selectionRect.hit(point->mPos)) {
                point->select();
            }
            else {
                point->backToRememberedStatus();
            }
        }
    }
}



bool GrBezierValueCurve::setTypeOfSelectedPoints(GrBezier::PointType pointType) noexcept {

	bool changed = false;

	i32_t pointN = length();
	if (pointN < 2)
		return changed;


	for (i32_t i = 0; i < pointN; i++) {

		GrBezierValueCurvePoint *l = pointAtIndex(i - 1);
		GrBezierValueCurvePoint *c = pointAtIndex(i);
		GrBezierValueCurvePoint *r = pointAtIndex(i + 1);

		if (c->isSelected() && c->mPointType != pointType) {
			
			switch (pointType) {
				case GrBezier::PointType::Linear:
					break;

				case GrBezier::PointType::Corner:
					if (c->mPointType == GrBezier::PointType::Linear ||
						c->mPointType == GrBezier::PointType::Right ||
						c->mPointType == GrBezier::PointType::Left) {
						if (l) {
							c->mLeft.mX = (l->mPos.mX - c->mPos.mX) / 2;
							c->mLeft.mY = 0;
						}
						if (r) {
							c->mRight.mX = (r->mPos.mX - c->mPos.mX) / 2;
							c->mRight.mY = 0;
						}
					}
					break;
				
				case GrBezier::PointType::Smooth1:
					if (c->mPointType == GrBezier::PointType::Linear ||
						c->mPointType == GrBezier::PointType::Corner ||
						c->mPointType == GrBezier::PointType::Right ||
						c->mPointType == GrBezier::PointType::Left) {
						if (l) {
							c->mLeft.mX = (l->mPos.mX - c->mPos.mX) / 2;
							c->mLeft.mY = 0;
						}
						if (r) {
							c->mRight.mX = (r->mPos.mX - c->mPos.mX) / 2;
							c->mRight.mY = 0;
						}
					}
					break;

				case GrBezier::PointType::Smooth2:
					if (c->mPointType == GrBezier::PointType::Linear ||
						c->mPointType == GrBezier::PointType::Corner ||
						c->mPointType == GrBezier::PointType::Right ||
						c->mPointType == GrBezier::PointType::Left) {
						r64_t length = 0;
						i32_t n = 0;
						if (l) {
							length = c->mPos.mX - l->mPos.mX;
							n++;
						}
						if (r) {
							length += r->mPos.mX - c->mPos.mX;
							n++;
						}
						if (n > 0) {
							length /= n * 2;
							c->mLeft.mX = -length;
							c->mRight.mX = length;
							c->mLeft.mY = 0;
							c->mRight.mY = 0;
						}
					}
					else if (c->mPointType == GrBezier::PointType::Smooth1) {
						GrVec2d v;
						if (l && r) {
							v = (-c->mLeft + c->mRight) / 2;
							c->mLeft = -v;
							c->mRight = v;
						}
						if (!l) {
							c->mLeft = -c->mRight;
						}
						else if (!r) {
							c->mRight = -c->mLeft;
						}
					}
					break;

				default:
					break;
			}
			
			c->mPointType = pointType;
			changed = true;
		}
	}

	return changed;
}



bool GrBezierValueCurve::horizontalCenterSelectedPoints() noexcept {
	
	bool changed = false;
	
	GrBezierValueCurvePoint *a = nullptr;
	GrBezierValueCurvePoint *b = nullptr;
	
    for (auto &point : mPoints) {
		if (a && b) {
			if (b->isSelected() && !a->isSelected() && !point.isSelected()) {
				b->mPos.mX = a->mPos.mX + (point.mPos.mX - a->mPos.mX) / 2;
				changed = true;
			}
		}
		a = b;
		b = &point;
	}
	
	if (changed)
		mustUpdate();
		
	return changed;
}



bool GrBezierValueCurve::verticalCenterSelectedPoints() noexcept {
	
	bool changed = false;
	
	GrBezierValueCurvePoint *a = nullptr;
	GrBezierValueCurvePoint *b = nullptr;
	
    for (auto &point : mPoints) {
		if (a && b) {
			if (b->isSelected() && !a->isSelected() && !point.isSelected()) {
				b->mPos.mY = a->mPos.mY + (point.mPos.mY - a->mPos.mY) / 2;
				changed = true;
			}
		}
		
		a = b;
		b = &point;
	}
	
	if (changed)
		mustUpdate();
		
	return changed;
}



bool GrBezierValueCurve::alignSelectedPoints(GrAlignment align) noexcept {
	
	i32_t n = selectedPointsCount();
	if (align == GrAlignment::Zero) {
		if (n < 1)
			return false;
	}
	else if (n < 2)
		return false;
	
	
	bool changed = false;
	GrRectd rect = boundingBox(true);
	r32_t y = 0;
	
	switch (align) {
			
		case GrAlignment::Top:
			y = rect.y2();
			break;
			
		case GrAlignment::Center:
			y = rect.centerY();
			break;
			
		case GrAlignment::Bottom:
			y = rect.mY;
			break;
			
		case GrAlignment::Zero:
			y = 0;
			break;
			
		default:
			return false;
	}
	
	
    for (auto &point : mPoints) {
		if (point.isSelected()) {
			point.mPos.mY = y;
			changed = true;
		}
	}

	if (changed)
		mustUpdate();
		
	return changed;
}



GrBezierValueCurvePoint *GrBezierValueCurve::addPoint() noexcept {

    GrBezierValueCurvePoint *result = nullptr;

    try {
        mPoints.push_back(GrBezierValueCurvePoint());
        auto point = lastPoint();
        Gr::exc(point == nullptr, Gr::ERR_SPECIFIC);
        point->mBezierValueCurve = this;
        mustUpdate();
        result = point;
    }
    catch (const std::exception &e) {
        // Todo: Message to app
        std::cerr << "GrBezierValueCurve::addPoint std::exception: " << e.what() << std::endl; // TODO:!!!!
    }

    return result;
}



GrBezierValueCurvePoint *GrBezierValueCurve::addPoint(r64_t x, r64_t y, r64_t lx, r64_t ly, r64_t rx, r64_t ry, GrBezier::PointType pointType, GrBezierValueCurvePoint::Status status) noexcept {
	
    GrBezierValueCurvePoint *result = nullptr;

    try {
        mPoints.push_back(GrBezierValueCurvePoint());

        auto point = lastPoint();
        Gr::exc(point == nullptr, Gr::ERR_SPECIFIC);
    
        point->mBezierValueCurve = this;
        point->mPos.mX = x;
        point->mPos.mY = y;
        point->mLeft.mX = lx;
        point->mLeft.mY = ly;
        point->mRight.mX = rx;
        point->mRight.mY = ry;
        point->mPointType = pointType;
        point->mStatus = status;
    
        mustUpdate();
    
        result = point;
    }
    catch (const std::exception &e) {
        // Todo: Message to app
        std::cerr << "GrBezierValueCurve::addPoint std::exception: " << e.what() << std::endl; // TODO:!!!!
    }

    return result;
}



bool GrBezierValueCurve::removePoint(i32_t index) noexcept {
	
	if (index >= 0 && index < (i32_t)mPoints.size() - 1) {
        mPoints.erase(mPoints.begin() + index);
        mustUpdate();
        return true;
	}
	
	return false;
}



i32_t GrBezierValueCurve::removeSelectedPoints() noexcept {

    i32_t result = 0;

    if (selectedPointsCount() > 0) {

        i32_t n = (i32_t)mPoints.size();

        mPoints.erase(std::remove_if(mPoints.begin(), mPoints.end(), [](const GrBezierValueCurvePoint &point) {
            return point.isSelected() && point.isDeleteable() && !point.isDecayBegin();
        }), mPoints.end());

        result = n - (i32_t)mPoints.size();
        if (n > 0) {
            mustUpdate();
        }
	}

    return result;
}



void GrBezierValueCurve::clear() noexcept {
	
    mPoints.clear();
}



void GrBezierValueCurve::flipVertical() noexcept {
	
	if (hasPoints()) {
		
		r64_t minY, maxY;
		rangeY(minY, maxY);
		r64_t offset = minY + maxY;
		
        for (auto &point : mPoints) {
			point.mPos.mY = offset - point.mPos.mY;
			point.mLeft.mY = -point.mLeft.mY;
			point.mRight.mY = -point.mRight.mY;
		}
		
		mustUpdate();
	}
}



bool GrBezierValueCurve::split(i32_t segmentIndex, r32_t t, bool select) noexcept {
	
	if (segmentIndex < 0 || segmentIndex > length() - 1 || t <= 0 || t >= 1)
		return false;
	
	_update();
	
	auto pointA = pointAtIndex(segmentIndex);
	auto pointB = pointAtIndex(segmentIndex + 1);
	if (!pointA || !pointB)
		return false;
	
	GrBezier bezier(*pointA, *pointB);
	
	GrBezier subBezier0, subBezier1;
	bezier.split(t, subBezier0, subBezier1);
	
	GrBezier::PointType pointType = GrBezier::PointType::Smooth1;
	if (pointA->mPointType == GrBezier::PointType::Linear && pointB->mPointType == GrBezier::PointType::Linear) {
		pointType = GrBezier::PointType::Linear;
	}
	
	auto newPoint = addPoint(subBezier1.mPoints[0].mX, subBezier1.mPoints[0].mY, 0, 0, 0, 0, pointType);
	if (!newPoint)
		return false;
	
	if (select)
		newPoint->select();
	
	newPoint->mLeft = subBezier0.mPoints[2] - subBezier0.mPoints[3];
	newPoint->mRight = subBezier1.mPoints[1] - subBezier1.mPoints[0];

	pointA->mRight = subBezier0.mPoints[1] - subBezier0.mPoints[0];
	pointB->mLeft = subBezier1.mPoints[2] - subBezier1.mPoints[3];

	
	if (pointA->mPointType == GrBezier::PointType::Smooth2)
		pointA->mPointType = GrBezier::PointType::Smooth1;
	if (pointB->mPointType == GrBezier::PointType::Smooth2)
		pointB->mPointType = GrBezier::PointType::Smooth1;
			
	mustUpdate();
			
	return true;
}



void GrBezierValueCurve::rememberAllPoints() noexcept {
	
    for (auto &point : mPoints) {
		point.remember();
	}
}




bool GrBezierValueCurve::moveRememberedSelectedPoints(const GrVec2d &delta) noexcept {
	
	bool changed = false;
	
    for (auto &point : mPoints) {

		if (point.isSelected()) {
			if (!point.isXFixed()) {
				r64_t newX = Gr::clampReal64(point.mRememberedPos.mX + delta.mX, mLimitMinX, mLimitMaxX);
				if (newX != point.mPos.mX) {
					point.mPos.mX = newX;
					changed = true;
				}
			}
			
			if (!point.isYFixed()) {
				r64_t newY = Gr::clampReal64(point.mRememberedPos.mY + delta.mY, mLimitMinY, mLimitMaxY);
				if (newY != point.mPos.mY) {
					point.mPos.mY = newY;
					changed = true;
				}
			}
		}
	}
	
	if (changed)
		mustUpdate();
		
	return changed;
}



void GrBezierValueCurve::mustSort() noexcept {
	
	_mMustSort = true;
	_mModificationCount++;
}



void GrBezierValueCurve::mustUpdate() noexcept {
	
	_mMustSort = true;
	_mMustUpdate = true;
	_mModificationCount++;
}



r32_t GrBezierValueCurve::lookUp(r32_t t, i32_t resolution) noexcept {
	
	_updateWeightedSamples(resolution);
	if (!mWeightedSamples)
		return 0;

	return mWeightedSamples->lookUp(t);
}



bool GrBezierValueCurve::fillLUT(GrLUT1 *lut) noexcept {
	
	if (!lut)
		return false;
	
	if (!_updateWeightedSamples(lut->getResolution()))
		return false;
	
	if (!lut->setByWeightedSamples(mWeightedSamples))
		return false;
	
	return true;
}



bool GrBezierValueCurve::fillEnvelopeAttackLUT(GrLUT1 *lut) noexcept {

	if (lut && mMode == Mode::Envelope) {

        i32_t endIndex = decayBeginIndex();
        printf("..fillEnvelopeAttackLUT endIndex: %d\n", endIndex);
		if (endIndex >= 0) {
			return _updateLUT(lut, 0, endIndex) == Gr::SUCCESS;
		}
	}
	
	return false;
}



bool GrBezierValueCurve::fillEnvelopeDecayLUT(GrLUT1 *lut) noexcept {
	
	if (lut && mMode == Mode::Envelope) {
		
		i32_t beginIndex = decayBeginIndex();
		if (beginIndex >= 0) {
			
			i32_t endIndex = length() - 1;
			if (endIndex > beginIndex) {
				return _updateLUT(lut, beginIndex, endIndex) == Gr::SUCCESS;
			}
		}
	}
	
	return false;
}



gr_err_t GrBezierValueCurve::fillBuffer(i32_t startIndex, i32_t endIndex, r32_t *buffer, i32_t length) noexcept {
	
	// TODO: Test, optimization

	if (!buffer)
		return Gr::ERR_NULL_DATA;

	if (length < 1)
		return Gr::ERR_BAD_ARGS;

	i32_t pointCount = this->length();
	if (pointCount < 2)
		return ERR_TO_FEW_POINTS;

	if (startIndex < 0 || startIndex >= pointCount - 1)
		return ERR_START_INDEX_OUT_OG_RANGE;

	if (endIndex < startIndex + 1 || endIndex >= pointCount)
		return ERR_END_INDEX_OUT_OG_RANGE;

	i32_t segmentCount = endIndex - startIndex;

	auto startPoint = pointAtIndex(startIndex);
	auto endPoint = pointAtIndex(endIndex);
	
	r64_t startX = startPoint->mPos.mX;
	r64_t endX = endPoint->mPos.mX;
	r64_t width = endX - startX;

	if (width <= 0)
		return ERR_INVALID_WIDTH;

	
	r64_t t = 0;
	i32_t index1 = 0;
	for (i32_t si = 0; si < segmentCount; si++) {

		i32_t pi1 = startIndex + si;
		i32_t pi2 = pi1 + 1;

		auto p1 = pointAtIndex(pi1);
		auto p2 = pointAtIndex(pi2);

		r64_t x1 = p1->mPos.mX;
		r64_t x2 = p2->mPos.mX;
		r64_t segmentWidth = x2 - x1;
		
		r64_t f = segmentWidth / width;
		t += f;
		
		i32_t index2 = std::round(t * length);

		GrVec2d bp1 = p1->mPos;
		GrVec2d bp2 = p1->mUsedRightPos;
		GrVec2d bp3 = p2->mUsedLeftPos;
		GrVec2d bp4 = p2->mPos;
			
		r32_t scale = 1.0f / width;
		bp1.mX = (bp1.mX - startX) * scale;
		bp2.mX = (bp2.mX - startX) * scale;
		bp3.mX = (bp3.mX - startX) * scale;
		bp4.mX = (bp4.mX - startX) * scale;
		
		GrBezier bezier(bp1, bp2, bp3, bp4);

		
		for (i32_t i = index1; i < index2; i++) {

			r64_t x = bp1.mX + (r64_t)(i - index1) / (index2 - index1) * (bp4.mX - bp1.mX);

			r64_t roots[3];
			i32_t n = GrMath::solveCubicBezier(bp1.mX, bp2.mX, bp3.mX, bp4.mX, x, roots);
			if (n > 0) {
				r64_t t = roots[0];
				GrVec2d sample = bezier.sample(t);
				buffer[i] = sample.mY;
			}

		}

		index1 = index2;
	}


	return Gr::SUCCESS;
}



void GrBezierValueCurve::_sortPoints() noexcept {
	
    if (_mMustSort) {
        
        std::sort(mPoints.begin(), mPoints.end(), sortPointsCompareFunction);
        _mMustSort = false;
    }
}



bool GrBezierValueCurve::sortPointsCompareFunction(const GrBezierValueCurvePoint &a, const GrBezierValueCurvePoint &b) {
        
    return a.mPos.mX < b.mPos.mX;
}



bool GrBezierValueCurve::_updateWeightedSamples(i32_t resolution) noexcept {

	return _updateWeightedSamples(0, length() - 1, resolution);
}



bool GrBezierValueCurve::_updateWeightedSamples(i32_t startPointIndex, i32_t endPointIndex, i32_t resolution) noexcept {

	if (_mWeightedSamplesModificationCount >= _mModificationCount &&
		_mWeightedSamplesResolution == resolution &&
		_mWeightedSamplesStartPointIndex == startPointIndex &&
		_mWeightedSamplesEndPointIndex == endPointIndex)
		return true;		// Nothing changed since last update
	
	if (resolution < 1)
		return false;
	
	if (length() < 2)
		return false;
	
    startPointIndex = Gr::clampInt32(startPointIndex, 0, length() - 1);
    endPointIndex = Gr::clampInt32(endPointIndex, startPointIndex + 1, length() - 1);
	i32_t pointN = endPointIndex - startPointIndex + 1;
	if (pointN < 2)
		return false;
	
	if (!mWeightedSamples) {
		mWeightedSamples = new GrWeightedSamples(resolution);
	}
	else {
		if (mWeightedSamples->setResolution(resolution) != Gr::SUCCESS)
			return false;
	}

	if (!mWeightedSamples) {
		GrApp::addError(Gr::ERR_FATAL, "GrBezierCurve::_updateWeightedSamples()");
		return false;
	}
	

	mWeightedSamples->clear();
	
	
	_update();

    auto startPoint = pointAtIndex(startPointIndex);
    auto endPoint = pointAtIndex(endPointIndex);
	
	r64_t minX = startPoint ? startPoint->mPos.mX : 0.0;
	r64_t maxX = endPoint ? endPoint->mPos.mX : 0.0;
	r64_t width = maxX - minX;
	if (width < DBL_MIN)
		width = DBL_MIN;
	r64_t scale = 1.0 / width;
		
	for (i32_t i = 1; i < pointN; i++) {
			
        auto cp1 = pointAtIndex(startPointIndex + i - 1);
        auto cp2 = pointAtIndex(startPointIndex + i);
			
		GrVec2d bp1 = cp1->mPos;
		GrVec2d bp2 = cp1->mUsedRightPos;
		GrVec2d bp3 = cp2->mUsedLeftPos;
		GrVec2d bp4 = cp2->mPos;
			
		bp1.mX = (bp1.mX - minX) * scale;
		bp2.mX = (bp2.mX - minX) * scale;
		bp3.mX = (bp3.mX - minX) * scale;
		bp4.mX = (bp4.mX - minX) * scale;
		
		GrBezier bezier(bp1, bp2, bp3, bp4);
		mWeightedSamples->addBezier(bezier, 256);		// Todo: configurable resolution?
	}
	
	mWeightedSamples->finish();
	
	
	_mWeightedSamplesModificationCount = _mModificationCount;
	_mWeightedSamplesResolution = resolution;
	_mWeightedSamplesStartPointIndex = startPointIndex;
	_mWeightedSamplesEndPointIndex = endPointIndex;
	
	
	return true;
}



gr_err_t GrBezierValueCurve::_updateLUT(GrLUT1 *lut) noexcept {
	
    return _updateLUT(lut, 0, length() - 1);
}



gr_err_t GrBezierValueCurve::_updateLUT(GrLUT1 *lut, i32_t startPointIndex, i32_t endPointIndex) noexcept {
	
	if (!lut)
		return Gr::ERR_NULL_DATA;
	
	if (!_updateWeightedSamples(startPointIndex, endPointIndex, lut->getResolution()))
		return Gr::ERR_SPECIFIC;
	
	lut->setByWeightedSamples(mWeightedSamples);
	
	return Gr::SUCCESS;
}



bool GrBezierValueCurve::_update() noexcept {

	_sortPoints();

	i32_t pointN = length();

	if (_mMustUpdate && pointN > 1) {

		// Pass 1, left to right

		for (i32_t i = 0; i < pointN - 1; i++) {
			
            auto p0 = pointAtIndex(i);
            auto p1 = pointAtIndex(i + 1);

			if (p0->mRight.mX < 0)
				p0->mRight.mX = 0;

			GrVec2d v = p0->mRight;
			if (v.mX > 0) {
				if (v.mX > p1->mPos.mX - p0->mPos.mX) {
					v.mX = p1->mPos.mX - p0->mPos.mX;
					v.mY = p0->mRight.mY * v.mX / p0->mRight.mX;
				}
			}

			p0->mRightPos = p0->mPos + p0->mRight;
			p0->mUsedRightPos = p0->mPos + v;
		}


		// Pass 2, right to left
		
		for (i32_t i = pointN - 1; i > 0; i--) {
			
            auto p0 = pointAtIndex(i);
            auto p1 = pointAtIndex(i - 1);
			
			if (p0->mLeft.mX > 0)
				p0->mLeft.mX = 0;

			GrVec2d v = p0->mLeft;
			if (v.mX < 0) {
				if (v.mX < p1->mPos.mX - p0->mPos.mX) {
					v.mX = p1->mPos.mX - p0->mPos.mX;
					v.mY = p0->mLeft.mY * v.mX / p0->mLeft.mX;
				}
			}
			p0->mLeftPos = p0->mPos + p0->mLeft;
			p0->mUsedLeftPos = p0->mPos + v;
		}


		// Pass 3, automatic right continuity
		
        auto p = pointAtIndex(0);
		if (p->mPointType == GrBezier::PointType::Right) {
			p->mUsedRightPos = p->mPos;
		}

		for (i32_t i = 1; i < pointN - 1; i++) {

            auto c = pointAtIndex(i);

			if (c->mPointType == GrBezier::PointType::Right) {

                auto l = pointAtIndex(i - 1);
                auto r = pointAtIndex(i + 1);

				GrVec2d v = c->mPos - (l->usesRightControl() ? l->mUsedRightPos : l->mPos);
				GrLined line(0, 0, v.mX, v.mY);
				r64_t rightPos = (r->mPos.mX - c->mPos.mX) / 2;


				GrLined topLine(0, 1, rightPos, 1);
				GrVec2d iv;
				if (line.intersect(topLine, iv)) {
					if (iv.mX > 0 && iv.length() < v.length())
						v = iv;
				}

				GrLined bottomLine(0, -1, rightPos, -1);
				if (line.intersect(bottomLine, iv)) {
					if (iv.mX > 0 && iv.length() < v.length())
						v = iv;
				}

				GrLined rightLine(rightPos, -1, rightPos, 1);
				if (line.intersect(rightLine, iv)) {
					if (iv.mX > 0 && iv.length() < v.length())
						v = iv;
				}

				c->mUsedRightPos = c->mPos + v;
			}
		}


		// Pass 4, automatic left continuity

		p = pointAtIndex(pointN - 1);
		if (p->mPointType == GrBezier::PointType::Left) {
			p->mUsedLeftPos = p->mPos;
		}

		for (i32_t i = pointN - 2; i > 0; i--) {

            auto c = pointAtIndex(i);

			if (c->mPointType == GrBezier::PointType::Left) {

                auto l = pointAtIndex(i - 1);
                auto r = pointAtIndex(i + 1);

				GrVec2d v = (r->usesLeftControl() ? r->mUsedLeftPos : r->mPos) - c->mPos;
				GrLined line(0, 0, v.mX, v.mY);
				r64_t leftPos = (l->mPos.mX - c->mPos.mX) / 2;

				GrVec2d iv;

				GrLined leftLine(leftPos, -1, leftPos, 1);
				if (line.intersect(leftLine, iv)) {
					if (iv.mX < 0 && iv.length() < v.length())
						v = -iv;
				}

				GrLined topLine(leftPos, 1, 0, 1);
				if (line.intersect(topLine, iv)) {
					if (iv.mX < 0 && iv.length() < v.length())
						v = -iv;
				}

				GrLined bottomLine(leftPos, -1, 0, -1);
				if (line.intersect(bottomLine, iv)) {
					if (iv.mX < 0 && iv.length() < v.length())
						v = -iv;
				}

				c->mUsedLeftPos = c->mPos - v;
			}
		}


		_mMustUpdate = false;
		return true;
	}
	
	return false;
}



void GrBezierValueCurve::setViewportToFit(GrViewport &viewport, bool fitAllFlag) noexcept {
	
	if (!hasPoints())
		return;
	
	if (selectedPointsCount() < 1)
		fitAllFlag = true;
		
		
	i32_t n = 0;
	r64_t minX = DBL_MAX, minY = DBL_MAX, maxX = -DBL_MAX, maxY = -DBL_MAX;
		
    i32_t index = 0;
    i32_t lastIndex = length() - 1;

    for (auto &point : mPoints) {
			
		if (fitAllFlag || point.isSelected()) {
				
			minX = GR_MIN(minX, point.mPos.mX);
			maxX = GR_MAX(maxX, point.mPos.mX);
			minY = GR_MIN(minY, point.mPos.mY);
			maxY = GR_MAX(maxY, point.mPos.mY);
				
			if (point.hasVisibleControlPoints()) {
				if (index == 0) {
					minX = GR_MIN(minX, point.mLeftPos.mX);
					minX = GR_MIN(minX, point.mRightPos.mX);
				}
					
				if (index == lastIndex) {
					maxX = GR_MAX(maxX, point.mLeftPos.mX);
					maxX = GR_MAX(maxX, point.mRightPos.mX);
				}
					
				minY = GR_MIN(minY, point.mLeftPos.mY);
				minY = GR_MIN(minY, point.mRightPos.mY);
					
				maxY = GR_MAX(maxY, point.mLeftPos.mY);
				maxY = GR_MAX(maxY, point.mRightPos.mY);
			}
				
			n++;
		}

        index++;
	}
	
	if (n > 1) {
		
		r64_t newXRange = Gr::clampReal64(std::fabs(maxX - minX), 0.1, DBL_MAX);
		r64_t newYRange = Gr::clampReal64(std::fabs(maxY - minY), 0.1, DBL_MAX);
		
		minX -= newXRange * 0.1;
		maxX += newXRange * 0.1;
		minY -= newYRange * 0.1;
		maxY += newYRange * 0.1;
		
		newXRange = std::fabs(maxX - minX);
		newYRange = std::fabs(maxY - minY);
		
		viewport.setRange(minX, maxX, minY, maxY);
	}
}



void GrBezierValueCurve::saveData(GrFile *file) {
	
	if (file && file->canWrite()) {
		
        file->writeClass("BezierValueCurve");
        i32_t n = length();
        file->writeLineInt32("Length", n);
        
        if (mMode == Mode::Envelope) {
            file->writeLineInt32("DecayBegin", decayBeginIndex());
        }
        
        for (auto &point : mPoints) {
            point.saveData(file, mFractionalDigits);
        }
		
        file->writeClassEnd();
	}
}



void GrBezierValueCurve::readData(GrFile *file) {
	/* TODO:!!!!
	if (file && file->canRead()) {
		
	 i32_t n = -1;
     file->nextInt32(n);		// Number of points
		if (n < 2)					// Minimum of two points needed
            Gr::exc(Gr::ERR_FILE_BAD_CONTENT);
		
	 i32_t decayIndex = -1;
		if (mMode == Mode::Envelope)
     file->nextInt32(decayIndex);
		
		clear();
		
		for (i32_t i = 0; i < n; i++) {
			
     file->readLine();
			
			if (file->hasKey())
                Gr::exc(Gr::ERR_FILE_BAD_CONTENT);
			
	 i32_t pointType;
	 r64_t x, y, lx, ly, rx, ry;
			GrBezierValueCurvePoint::Status status = GrBezierValueCurvePoint::Status::None;
			
     file->nextInt32(pointType);
     file->nextReal64(x);
     file->nextReal64(y);
			
			switch ((GrBezier::PointType)pointType) {
				case GrBezier::PointType::Corner:
				case GrBezier::PointType::Smooth1:
				case GrBezier::PointType::Smooth2:
     file->nextReal64(lx);
     file->nextReal64(ly);
     file->nextReal64(rx);
     file->nextReal64(ry);
					break;
					
				default:
					break;
			}
			
            auto point = addPoint(x, y, lx, ly, rx, ry, (GrBezier::PointType)pointType, status);
			
			if (i == decayIndex) {
				point->changeStatus(GrBezierValueCurvePoint::Status::DecayBegin, true);
				point->setUndeletable(true);
			}
		}
	}
	
     file->readLine();
	if (!file->isKey("End"))
        Gr::exc(Gr::ERR_FILE_BAD_CONTENT);
	
	_mModificationCount = 0;		// New curve, no modifications
	 */
}



gr_err_t GrBezierValueCurve::fileReaderSetValue(GrFileReader *reader) noexcept {

    if (auto part = reader->lastPartFromStack()) {

        if (part->type() == GrFileReaderPart::VALUE) {
            if (part->param() == "Length") {
                printf("Length: %d, value is not used!\n",  part->value().int32()); // TODO:!!!!
                return Gr::SUCCESS;
            }
            else if (part->param() == "DecayBegin") {
                _mReadDecayPointIndex = part->value().int32();
            }
        }
    }

    return Gr::SUCCESS;
}



gr_err_t GrBezierValueCurve::fileReaderNewObject(GrFileReader *reader) noexcept {

    if (auto part = reader->lastPartFromStack()) {

        if (part->value() == "Point") {
            auto point = addPoint();    // TODO: Error if failed!
            reader->pushReceiver(point);
            return Gr::SUCCESS;
        }
        else {
            // TODO: Add message!
        }
    }

    return Gr::ERR_FILE_UNSUPPORTED_CONTENT;

}




/*
 *	GrBezierValueCurveDrawSettings
 *
 ********************************************************************************/



GrBezierValueCurveDrawSettings::GrBezierValueCurveDrawSettings() noexcept {
	
	mPointColors[(i32_t)GrBezier::PointType::Linear].set(1, 1, 1);
	mPointColors[(i32_t)GrBezier::PointType::Corner].set(0.5f, 0.1f, 0.5f);
	mPointColors[(i32_t)GrBezier::PointType::Smooth1].set(0.9f, 0.3f, 0.1f);
	mPointColors[(i32_t)GrBezier::PointType::Smooth2].set(1, 0.8f, 0.2f);
	mPointColors[(i32_t)GrBezier::PointType::Right].set(0.7f, 0.1f, 0.1f);
	mPointColors[(i32_t)GrBezier::PointType::Left].set(0.1f, 0.7f, 0.1f);
}



GrRGB GrBezierValueCurveDrawSettings::pointColor(GrBezierValueCurvePoint *point) const noexcept {
	
	return point ? mPointColors[(i32_t)point->pointType()] : GrRGB();
}



void GrBezierValueCurveDrawSettings::setStrokeColor(GrRGB &color) noexcept {
	
	mStrokeColor = color;
	mPointColors[(i32_t)GrBezier::PointType::Linear] = color;
}



