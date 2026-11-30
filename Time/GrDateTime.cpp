//
//  GrDateTime.mm
//  GrLib
//
//  Created by Roald Christesen on 17.11.15.
//

#include "GrDateTime.h"
#include "GrCalendar.h"
#include <sys/time.h>	// for timeval structure



GrDateTime::GrDateTime() {
}



GrDateTime::GrDateTime(GrCalendar *calendar) {

    set(calendar);
}



GrDateTime::~GrDateTime() {
}



void GrDateTime::set(GrCalendar *calendar) {
	
	if (!calendar) {
	}
	else
		calendar->toDateTime(*this);
}



void GrDateTime::toDateStr(char *outStr, i32_t strSize) const noexcept {
	
    if (outStr)
		snprintf(outStr, strSize, "%02d.%02d.%d", mDay, mMonth, mYear);
}



void GrDateTime::toTimeStr(char *outStr, i32_t strSize) const noexcept {

    if (outStr)
		snprintf(outStr, strSize, "%02d:%02d:%02d", mHour, mMinute, mSecond);
}



void GrDateTime::toDateString(GrString &outString) const noexcept {

    char buffer[20];
    toDateStr(buffer, 20);
    outString = buffer;
}



void GrDateTime::toTimeString(GrString &outString) const noexcept {
    
    char buffer[20];
    toTimeStr(buffer, 20);
    outString = buffer;
}

