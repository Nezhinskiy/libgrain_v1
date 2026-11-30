//
//  GrTimeStamp.cpp
//  GrLib
//
//  Created by Roald Christesen on 17.11.15.
//

#include "GrTimeStamp.h"
#include "GrApp.h"
#include "GrCalendar.h"
#include <sys/time.h>	// for timeval structure



void GrTimeStamp::now() noexcept {

	mValue = (gr_time_t)(([NSDate timeIntervalSinceReferenceDate] + NSTimeIntervalSince1970) * 1000);
}



void GrTimeStamp::set(GrCalendar *calendar) noexcept {

	if (calendar)
		mValue = calendar->timeStampValue();
}



void GrTimeStamp::toStr(char *outStr, i32_t strSize) const noexcept {

	GrTimeStamp::timeStampToStr(mValue, outStr, strSize);
}



void GrTimeStamp::toString(GrString &outString) const noexcept {

    char buffer[100];
    GrTimeStamp::timeStampToStr(mValue, buffer, 100);
    outString = buffer;
}



void GrTimeStamp::currentTimeToStr(char *outStr, i32_t strSize) noexcept {

    GrTimeStamp ts;
    ts.toStr(outStr, strSize);
}



void GrTimeStamp::timeStampToStr(gr_time_t time, char *outStr, i32_t strSize) noexcept {

    if (outStr) {
        
        GrCalendar *calendar = GrApp::calendar();
        GrDateTime dateTime;
        calendar->toDateTime(time, dateTime);
        
        char dateStr[20];
        char timeStr[20];
        
        dateTime.toDateStr(dateStr, 20);
        dateTime.toTimeStr(timeStr, 20);
        
        snprintf(outStr, strSize, "%s %s", dateStr, timeStr);
    }
}
