//
//  GrCalendar.h
//  GrLib
//
//  Created by Roald Christesen on 17.11.15.
//

/**
 *  @brief Calendar.
 *
 */


#ifndef __GrCalendar_h__
#define __GrCalendar_h__

#include "GrRefOb.h"
#include "GrTimeStamp.h"
#include "GrDateTime.h"



class GrCalendar : public GrRefOb {

private:
	GrTimeStamp mTimeStamp;
	NSCalendar *_mNSCalendar;
	const char *mDayNames[7];
	const char *mMonthNames[12];


public:
	GrCalendar();
	~GrCalendar();
	
	virtual const char *className() const noexcept { return "GrCalendar"; }

	NSCalendar *nsCalendar() { return _mNSCalendar; }
	

	void set(GrTimeStamp &timeStamp) { mTimeStamp.set(timeStamp); }
	void setTimeStampValue(gr_time_t value) { mTimeStamp.setValue(value);	}

	void setByDate(u16_t day, u16_t month, i32_t year);
	void setByDateTime(u16_t day, u16_t month, i32_t year, u16_t hour, u16_t minute, u16_t second);

	void setByQTMovieTime(i64_t time);


	GrTimeStamp timeStamp() { return mTimeStamp; }
    gr_time_t timeStampValue() { return mTimeStamp.mValue; }

	const char *nameOfDay(u16_t dayOfWeek) const noexcept;
	const char *nameOfDay(GrDateTime *dateTime) const noexcept;

	const char *nameOfMonth(u8_t month);
	const char *nameOfMonth(GrDateTime *dateTime);
	
    i8_t daysInMonth(i8_t month, i32_t year);
    i16_t daysInYear(i32_t year);
    bool isLeapYear(i32_t year);
	
	void toDateTime(GrDateTime &outDateTime);
    void toDateTime(gr_time_t time, GrDateTime &outDateTime);

	void toDateTimeStr(char *outStr, i32_t strSize);
};



#endif  /* __GrCalendar_h__ */
