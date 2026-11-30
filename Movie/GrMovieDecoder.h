//
//  GrMovieDecoder.h
//  GrLib
//
//  Created by Roald Christesen on 08.02.16.
//

#ifndef __GrMovieDecoder_h__
#define __GrMovieDecoder_h__

#include "Gr.h"
#include "GrDimension.h"
#include "GrString.h"
#include "GrRefOb.h"
#include "GrImage.h"
#include "GrMovieFile.h"
#include "GrMovieFrame.h"
#include "GrMessage.h"
#include <string.h>
#include <stddef.h>



class GrMovieFrame;
class GrDynamicBuffer;



typedef void (*GrMovieDecoderNextVideoFrameAction)(GrMovieDecoder *movieDecoder, void *infoPtr);
typedef void (*GrMovieDecoderNextAudioFrameAction)(GrMovieDecoder *movieDecoder, void *infoPtr);



class GrMovieDecoder : public GrRefOb {

public:
    enum {
        ERR_READING_NOT_STARTET = Gr::ERR_SPECIFIC,
        
    };

    enum class ReadFlags {
        Video = 0x1,
        Audio = 0x2,
        VideoAndAudio = Video | Audio
    };
    
protected:
    GrString mFilePath;
    bool mCanRead = false;
    GrMovieFrame mFrame;
    gr_err_t mContructErr = Gr::ERR_NONE;
    
public:
	GrMovieDecoder(const GrString &filePath);
	virtual ~GrMovieDecoder();
	
	virtual const char *className() const noexcept override { return "GrMovieDecoder"; }
    
    
    virtual gr_err_t constuctErr() noexcept { return mContructErr; }
    virtual bool hasConstuctErr() noexcept { return mContructErr != Gr::SUCCESS; }

    virtual void setPixelFormat(GrPixelFormat::Mode mode) noexcept {}   // TODO: Implement!
    virtual i32_t videoFrameCount() noexcept { return 0; }
    GrMovieFrame *framePtr() noexcept { return &mFrame; };
    GrString filePath() noexcept { return mFilePath; }

    virtual gr_err_t startReading(ReadFlags readFlags = ReadFlags::VideoAndAudio) noexcept { return Gr::ERR_UNKNOWN; }
    virtual gr_err_t readNextVideoFrame(GrMovieDecoderNextVideoFrameAction action, void *infoPtr) noexcept { return Gr::ERR_UNKNOWN; }
    virtual gr_err_t readNextAudioFrame(GrMovieDecoderNextAudioFrameAction action, void *infoPtr) noexcept { return Gr::ERR_UNKNOWN; }
    virtual gr_err_t readSingleFrame(i32_t frameIndex) noexcept { return Gr::ERR_UNKNOWN; }
};



#endif  /* __GrMovieDecoder_h__ */
