//
//  GrMusicScoreRenderer.cpp
//  GrLib
//
//  Created by Roald Christesen on 20.06.15.
//

#include "GrMusicScoreRenderer.h"
#include "GrMusicScore.h"
#include "GrMusicSegment.h"
#include "GrMusicTrack.h"
#include "GrMusicItem.h"
#include "GrMusicPart.h"
#include "GrProgressBar.h"
#include "GrMusicRenderSegment.h"
#include "GrMusicRenderNote.h"
#include "GrSignal.h"
#include "GrAudioSpatSys.h"
#include "GrAudioInstrument.h"
#include "GrArray.h"
#include "GrTimeStamp.h"



GrMusicScoreRenderer::GrMusicScoreRenderer(i32_t sampleRate) noexcept : GrRefOb() {

	mSampleRate = sampleRate;
	_mRenderNote = new GrMusicRenderNote(sampleRate);
	_mRenderSegment = new GrMusicRenderSegment(512);

	// TODO: Number of channels comes later
	
	_mNoteRenderBuffer = new GrSignal(8, sampleRate, GrDataType::Real32, true, sampleRate * 8);
	_mRenderNote->setRenderBuffer(_mNoteRenderBuffer);
}



GrMusicScoreRenderer::~GrMusicScoreRenderer() noexcept {

    GR_RELEASE(mScore);

    GR_RELEASE(_mRenderNote);
	GR_RELEASE(_mRenderSegment);
	GR_RELEASE(_mNoteRenderBuffer);
}



/**
 *  @brief Set score to render.
 */
void GrMusicScoreRenderer::setScore(GrMusicScore *score) noexcept {

	if (score != mScore) {
		GR_RELEASE(mScore);
		GR_RETAIN(score);
		mScore = score;
	}
}



void GrMusicScoreRenderer::setSegment(GrMusicSegment *segment) noexcept {

	if (segment != mSegment) {
		GR_RELEASE(mSegment);
		GR_RETAIN(segment);
		mSegment = segment;
	}
}


void GrMusicScoreRenderer::setInstrument(GrAudioInstrument *instrument) noexcept {

	if (instrument != mInstrument) {
		GR_RELEASE(mInstrument);
		GR_RETAIN(instrument);
		mInstrument = instrument;
	}
}



void GrMusicScoreRenderer::setDestinationBuffer(GrSignal *destinationBuffer) noexcept {

	if (destinationBuffer != mMasterDestinationBuffer) {
		GR_RELEASE(mMasterDestinationBuffer);
		GR_RETAIN(destinationBuffer);
		mMasterDestinationBuffer = destinationBuffer;
	}
}



/**
 *  @brief Render the score.
 *
 *  @param offset Where to start rendering, if negative, default will be used.
 *  @param length The length to render, if negative, default will be used.
 */
gr_err_t GrMusicScoreRenderer::renderScore(i64_t offset, i64_t length) noexcept {

	// Todo: Find the correct length of the resulting buffer
    // Todo: Use parameters offset and length

	gr_err_t resultErrCode = Gr::ERR_NONE;

	try {
		
		_clearAllErrCodes();    // Used for error handling.

        if (mReferenceFreq < 0.0001f || mReferenceFreq > 10000.0f) {
            Gr::exc(ERR_REFERENCE_FREQ_OUT_OF_BOUNDS);
        }

        Gr::exc(mScore == nullptr, ERR_NO_SCORE);
        Gr::exc(mMasterDestinationBuffer == nullptr, ERR_NO_DESTINATION_BUFFER);
        Gr::exc(mSpatSys == nullptr, ERR_NO_SPAT_SYS);


		// Check the destination buffer and clear it.

        mMasterDestinationBuffer = GrSignal::checkSetup(mMasterDestinationBuffer, mSpatSys->getSpeakerCount(), mSampleRate, GrDataType::Real32, mSampleRate * 60 * 10);	// TODO: sampleCount
        Gr::exc(mMasterDestinationBuffer == nullptr, Gr::ERR_MEM_CANT_ALLOCATE);
        mMasterDestinationBuffer->print();

		mMasterDestinationBuffer->clear();


		// Update the score timing LUT.

		mScore->updateTimingLUT();


		// Count all notes in the score.

		i32_t noteCount = mScore->countAllRenderNotes();
		progressStart(noteCount);
		

		// Step through all parts in the score.

        GrRefListIterator iter(mScore->itemsPtr());
		while (auto item = (GrMusicItem *)iter.next()) {
            
            Gr::exc(item == nullptr, Gr::ERR_FATAL);

            if (item->isPart()) {
				_mErrCode_segment = renderPart((GrMusicPart *)item);
                std::cout << "_mErrCode_segment: " << _mErrCode_segment << std::endl;
                Gr::exc(_mErrCode_part == ERR_RENDERING_CANCELED, ERR_RENDERING_CANCELED);
                Gr::exc(_mErrCode_segment, ERR_RENDER_SEGMENT_FAILED);
			}
		}
	}
	catch (gr_err_t excValue) {
        printf("GrMusicScoreRenderer::renderScore excValue: %d\n", excValue); // Todo!!!!
		resultErrCode = excValue;
	}
	catch (...) {
		resultErrCode = Gr::ERR_UNKNOWN;
	}
	
	mMasterDestinationBuffer->normalize();
	progressStop();

	return resultErrCode;
}



/**
 *  @brief Render all unmuted layers of a part.
 *
 *  @param part Pointer to the part to be rendered.
 */

gr_err_t GrMusicScoreRenderer::renderPart(GrMusicPart *part) noexcept {


	gr_err_t resultErrCode = Gr::ERR_NONE;
    
    if (part == nullptr) {
        return ERR_NO_PART;
    }

	i32_t noteCount = part->getNoteCount();
    if (noteCount < 1) {
        return Gr::SUCCESS;
    }
    
    if (mScore == nullptr) {
        return ERR_NO_SCORE;
    }


	mPart = part;
	mSegment = part->mSegment;
    if (mSegment == nullptr) {
        return ERR_NO_SEGMENT;
    }

	GrMusicTrack *track = mScore->trackAtIndex(mPart->mTrackIndex);
    if (track == nullptr) {
        return ERR_NO_TRACK;
    }

	setInstrument(track->getInstrument());
    if (mInstrument == nullptr) {
        return ERR_NO_INSTRUMENT;
    }

    mInstrument->setSpatSys(mSpatSys);

    if (mInstrument->canRender() == false) {
        return ERR_INSTRUMENT_CAN_NOT_RENDER;
    }

    if (part->mustRender(mInstrument) == false) {
        return Gr::SUCCESS;
    }

    if (_mRenderSegment == nullptr) {
        return ERR_NO_RENDER_SEGMENT;
    }

    if (_mNoteRenderBuffer == nullptr) {
        return ERR_NO_NOTE_RENDER_BUFFER;
    }

    if (mMasterDestinationBuffer == nullptr) {
        return ERR_NO_DESTINATION_BUFFER;
    }


	_mRenderSegment->setScore(mScore);
	_mRenderSegment->setPart(part);


	i32_t sampleRate = mMasterDestinationBuffer->sampleRate();
    if (sampleRate < GrAudio::MIN_SAMPLE_RATE || sampleRate > GrAudio::MAX_SAMPLE_RATE) {
        return Gr::ERR_SIGNAL_SAMPLE_RATE_OUT_OF_RANGE;
    }

	_mNoteRenderBuffer->setSampleRate(sampleRate);
	_mRenderNote->setRenderBuffer(_mNoteRenderBuffer);


	i32_t partEndSampleIndex = mScore->lookUpTimingLUT(part->mPos + part->mLength);

 	for (i16_t layer = 0; layer < GrMusicSegment::LAYER_COUNT; layer++) {

        if (mSegment->isLayerRender(layer) == false || mSegment->getNoteCountOnLayer(layer) < 1) {
            continue;
        }

		switch (mInstrument->getPolyMode()) {

			case GrAudioInstrument::PolyMode::Piano:
				_mRenderSegment->setUpGroupsPitchMode(mReferenceFreq);
				break;
					
			case GrAudioInstrument::PolyMode::MonoLast:
				_mRenderSegment->setUpGroupsMonoMode();
				break;
					
			case GrAudioInstrument::PolyMode::Full:
			default:
				_mRenderSegment->setUpGroupsFullPolyMode();
				break;
		}
		
		_mRenderSegment->addNotesFromPart(part, layer);


		r64_t partPos = part->getPos();
        
        std::cout << "partPos: " << partPos << std::endl;

		try {

            i32_t noteGroupCount = _mRenderSegment->getNoteGroupCount();
			for (i32_t noteGroupIndex = 0; noteGroupIndex < noteGroupCount; noteGroupIndex++) {

				GrMusicRenderSegmentNoteGroup *noteGroup = _mRenderSegment->getNoteGroup(noteGroupIndex);
				if (noteGroup != nullptr) {

					i32_t noteCount = noteGroup->getCount();
                    if (noteCount > 0) {
                        std::cout << "noteCount: " << noteCount << " in noteGroup: " << noteGroupIndex << std::endl;
                    }
                    
                    for (i32_t noteIndex = 0; noteIndex < noteCount; noteIndex++) {
                        
                        // Cancel by user?
                        if (GrApp::areModifierKeysPressed(GrEvent::KeyMask_ModifierKeys)) {
                            Gr::exc(ERR_RENDERING_CANCELED);
                        }

                        GrMusicRenderSegmentNote *rsNote = _mRenderSegment->getNote(noteGroupIndex, noteIndex);
                        if (rsNote != nullptr) {

                            GrMusicNote *note = rsNote->mNote;

                            r32_t noteOccurence = note->mVariables[GrMusicNote::VARIABLE_RANDOM_OCCURRENCE];
                            if (noteOccurence >= (1.0f - FLT_EPSILON) || noteOccurence >= (Gr::random() - FLT_EPSILON)) {

                                progress();	// Todo: Implement!

                                GrMusicRenderSegmentNote *rsNextNote = nullptr;
                                if (mInstrument->isPolyModeFull() == false) {
                                    rsNextNote = _mRenderSegment->getNote(noteGroupIndex, noteIndex + 1);
                                }
                                
                                // std::cout << "rsNextNote: " << rsNextNote << std::endl;

                                _mErrCode_setNote = _mRenderNote->setNote(_mRenderSegment, mInstrument, rsNote, rsNextNote, partEndSampleIndex);
                                Gr::exc(_mErrCode_setNote, ERR_CANT_SET_NOTE);

                                
                                i32_t sampleCount = 0;
                                _mErrCode_renderInstrument = mInstrument->render(_mRenderNote, sampleCount);
                                // std::cout << "sampleCount: " << sampleCount << std::endl;
                                Gr::exc(_mErrCode_renderInstrument, ERR_INSTRUMENT_RENDER_FAILED);

                                i32_t sampleIndex = (i32_t)mScore->lookUpTimingLUT(rsNote->getPosInScore(partPos));
                                // std::cout << "sampleIndex: " << sampleIndex << std::endl;

                                mMasterDestinationBuffer->combineSamples(_mNoteRenderBuffer, sampleCount, 0, sampleIndex, GrSignalCombineMode::Add, 1.0f);
                            }
                        }
                    }
				}
			}

			part->renderDone();
		}
		catch (gr_err_t excValue) {
			resultErrCode = excValue;	// TODO: Save error
		}
		catch (...) {
			resultErrCode = Gr::ERR_UNKNOWN;
		}
	}


	return resultErrCode;
}



void GrMusicScoreRenderer::progressStart(i32_t noteCount) noexcept {

	if (mProgressBar) {
		mProgressBar->setLength(noteCount);
		mProgressBar->start();
	}
	
	_mRenderedNoteCount = 0;
}



void GrMusicScoreRenderer::progressStop() noexcept {

	if (mProgressBar)
		mProgressBar->stop();
}



void GrMusicScoreRenderer::progress() noexcept {

	_mRenderedNoteCount++;
	
	if (mProgressBar) {
		mProgressBar->setPos((r32_t)_mRenderedNoteCount);
	}
}



