//
//  GrMovieEncoder.cpp
//  GrLib
//
//  Created by Roald Christesen on 28.06.12.
//

#include "GrMovieEncoder.h"
#include "GrSignal.h"
#include "GrGraphicContext.h"



GrMovieEncoder::GrMovieEncoder() noexcept {
}



GrMovieEncoder::~GrMovieEncoder() noexcept {

	free(mFilePath);
	GR_RELEASE(mAudioBuffer);
    
    delete mFrame;
}



gr_err_t GrMovieEncoder::setUp(const GrString &filePath, i32_t frameWidth, i32_t frameHeight, u32_t frameTimeNumerator, u32_t frameTimeDenominator, VideoCodecType videoCodecType, i32_t readStartFrameIndex, i32_t readEndFrameIndex) noexcept {

	if (_mRunning)
		return ERR_ALLREADY_RUNNING;

	free(mFilePath);
	mFilePath = strdup(filePath.utf8());

	mFrameWidth = frameWidth;
	mFrameHeight = frameHeight;
	setFrameTime(frameTimeNumerator, frameTimeDenominator);
	mVideoCodecFourCC = (fourcc_t)videoCodecType;
	mReadStartFrameIndex = readStartFrameIndex;
	mReadEndFrameIndex = readEndFrameIndex;
	mCurrentFrameIndex = 0;
	mLastFrameIndex = readEndFrameIndex - readStartFrameIndex;

	return Gr::SUCCESS;
}



gr_err_t GrMovieEncoder::_initFrame() noexcept {
    
    gr_err_t result = Gr::SUCCESS;
    
    try {
        Gr::exc(mFrame != nullptr, Gr::SUCCESS);
        Gr::exc(mFrameWidth < 16 || mFrameHeight < 16, Gr::ERR_SPECIFIC);

        mFrame = GrImage::createRGBA(mFrameWidth, mFrameHeight);
        Gr::exc(!mFrame, Gr::ERR_MEM_CANT_ALLOCATE);
    }
    catch (gr_err_t excValue) {
        result = excValue;
    }
    
    return result;
}




void GrMovieEncoder::setAudioBuffer(GrSignal *audioBuffer) noexcept {
	
	GR_RELEASE(mAudioBuffer);

	GR_RETAIN(audioBuffer);
	mAudioBuffer = audioBuffer;
	
	if (audioBuffer) {
		mAudioSampleRate = audioBuffer->sampleRate();
		mAudioChannelCount = audioBuffer->channelCount();
	}
}




gr_err_t GrMovieEncoder::setProgressCallback(GrMovieEncoderCallbackFunction function, void *ref) noexcept {

	if (_mRunning)
		return ERR_ALLREADY_RUNNING;
	
	_mProgressCallbackFunction = function;
	_mProgressCallbackRef = ref;

	return Gr::SUCCESS;
}



gr_err_t GrMovieEncoder::checkForError() noexcept {

	if (!mFilePath)
		return ERR_NO_FILENAME;

	if (mFrameWidth < FRAME_MIN_WIDTH || mFrameHeight < FRAME_MIN_HEIGHT ||
		mFrameWidth & 0x1 || mFrameHeight & 0x1)		// width and height must be an even value
		return ERR_UNSUPPORTED_DIMENSION;

	return Gr::ERR_NONE;
}



gr_err_t GrMovieEncoder::start() {

	if (_mRunning)
		return ERR_ALLREADY_RUNNING;		// Do not start twice

	gr_err_t errCode = checkForError();
	if (errCode)
		return errCode;

	_mRunning = true;
	mCurrentFrameIndex = 0;
	
	return Gr::SUCCESS;
}



gr_err_t GrMovieEncoder::encodeFrame(GrImage *image) {

	if (!image)
		return ERR_NO_IMAGE;
	
	if (!image->isUsable())
		return ERR_UNUSABLE_IMAGE;
	
	if (!_mRunning)
		return ERR_NOT_STARTED;

	return Gr::SUCCESS;
}



gr_err_t GrMovieEncoder::finish() {

	if (!_mRunning)
		return ERR_NOT_RUNNING;		// Do not finish when not running

	free(mFilePath);
	mFilePath = nullptr;

	_mRunning = false;
	
	return Gr::SUCCESS;
}


gr_err_t GrMovieEncoder::_encodeFrameWorker() noexcept {
    
    gr_err_t result = Gr::SUCCESS;
    
    GrImage *image = nullptr;
    char srcFilePath[1000];

    try {
        Gr::exc(!mFrame, Gr::ERR_SPECIFIC);
            
        i32_t frameIndex = currentFrameIndex();
        snprintf(srcFilePath, 1000, mMovieFilePathFormatString.utf8(), frameIndex);
        printf("frameIndex: %d, path: %s\n", frameIndex, srcFilePath);

        image = GrImage::createFromFile(srcFilePath, GrDataType::Real32);
        Gr::exc(!image, Gr::ERR_MEM_CANT_ALLOCATE);
        
        GrGraphicContext gc(mFrame);
            
        mFrame->clear();

        mFrame->beginDrawing();
        gc.drawImage(image, GrRectd(0, 0, mFrameWidth, mFrameHeight), 1.0f);
        mFrame->endDrawing();
            
        encodeFrame(mFrame);
    }
    catch (gr_err_t errCode) {
        printf("Exception errCode = %d\n", errCode);
    }
        
    delete image;
    
    return result;
}



void GrMovieEncoder::_encodeFramesCallback(GrMovieEncoder *encoder) {

    encoder->_encodeFrameWorker();
    
    // TODO: Recognize errors!
}
