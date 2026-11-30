//
//  GrDateTime.h
//  GrLib
//
//  Created by Roald Christesen on 17.11.15.
//

/**
 *  @brief Date Time.
 *
 */


#ifndef __GrDateTime_h__
#define __GrDateTime_h__

#include "GrOb.h"


class GrCalendar;



class GrDateTime {
	
	friend class GrCalendar;

private:
	i8_t mDay;
	i8_t mMonth;
	i32_t mYear;
	
	i8_t mHour;
	i8_t mMinute;
	i8_t mSecond;
	
	i8_t mDayOfWeek;
	i16_t mDayOfYear;
	i8_t mWeekOfMonth;
	i8_t mWeekOfYear;
	

public:
	GrDateTime();
	GrDateTime(GrCalendar *calendar);
	~GrDateTime();
	
	
	void set(GrCalendar *calendar);
	
    void toDateStr(char *outStr, i32_t strSize) const noexcept;
    void toTimeStr(char *outStr, i32_t strSize) const noexcept;
    void toDateString(GrString &outString) const noexcept;
    void toTimeString(GrString &outString) const noexcept;
};



#endif  /* __GrDateTime_h__ */
