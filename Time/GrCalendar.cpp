//
//  GrCalendar.cpp
//  GrLib
//
//  Created by Roald Christesen on 17.11.15.
//

#include "GrCalendar.h"



GrCalendar::GrCalendar() {

	mTimeStamp.now();
	_mNSCalendar = [[[NSCalendar alloc] initWithCalendarIdentifier:NSCalendarIdentifierGregorian] retain];

	for (i32_t i = 0; i < 7; i++)
		mDayNames[i] = nullptr;

	for (i32_t i = 0; i < 12; i++)
		mMonthNames[i] = nullptr;
}



GrCalendar::~GrCalendar() {
    
	[_mNSCalendar release];
}



void GrCalendar::setByDate(u16_t day, u16_t month, i32_t year) {

	NSDateComponents *components = [[NSDateComponents alloc] init];
	[components setDay:day];
	[components setMonth:month];
	[components setYear:year];

	NSDate *date = [_mNSCalendar dateFromComponents:components];
	mTimeStamp.setSeconds([date timeIntervalSince1970]);
	
	[components release];
}



void GrCalendar::setByDateTime(u16_t day, u16_t month, i32_t year, u16_t hour, u16_t minute, u16_t second) {

	NSDateComponents *components = [[NSDateComponents alloc] init];
	[components setDay:day];
	[components setMonth:month];
	[components setYear:year];
	[components setHour:hour];
	[components setMinute:minute];
	[components setSecond:second];

	NSDate *date = [_mNSCalendar dateFromComponents:components];
	mTimeStamp.setSeconds([date timeIntervalSince1970]);

	[components release];
}



void GrCalendar::setByQTMovieTime(i64_t time) {
    
	mTimeStamp.setValue(((gr_time_t)time - GR_SECONDS_FROM_1904_TO_1970) * 1000);
}



const char *GrCalendar::nameOfDay(u16_t dayOfWeek) const noexcept {
	
    static const char *defaultNames[] = { "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday" };
	
	if (dayOfWeek < 0)
		dayOfWeek += 7;

	if (dayOfWeek >= 0 && dayOfWeek < 7) {
		if (mDayNames[dayOfWeek])
			return mDayNames[dayOfWeek];

		return defaultNames[dayOfWeek];
	}
	
	return "";
}



const char *GrCalendar::nameOfDay(GrDateTime *dateTime) const noexcept {

    if (dateTime)
		return nameOfDay(dateTime->mDayOfWeek);
	return "";
}



const char *GrCalendar::nameOfMonth(u8_t month) {
    
	const char *defaultNames[] = { "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "november", "December" };
	
	int index = month - 1;
	if (index >= 0 && index < 12) {
		if (mMonthNames[index])
			return mMonthNames[index];
		
		return defaultNames[index];
	}
	
	return "";
}



const char *GrCalendar::nameOfMonth(GrDateTime *dateTime) {
	if (dateTime)
		return nameOfMonth(dateTime->mMonth);
	return "";
}



void GrCalendar::toDateTime(gr_time_t time, GrDateTime &outDateTime) {
	
	NSCalendarUnit units =
		NSCalendarUnitYear |
		NSCalendarUnitMonth |
		NSCalendarUnitDay |
		NSCalendarUnitHour |
		NSCalendarUnitMinute |
		NSCalendarUnitSecond |
		NSCalendarUnitWeekday |
		NSCalendarUnitWeekOfMonth |
		NSCalendarUnitWeekOfYear;
	

	GR_MILLISECONDS_TO_SECONDS(time);
	
	NSDate *date = [NSDate dateWithTimeIntervalSince1970:GR_MILLISECONDS_TO_SECONDS(time)];
	NSDateComponents *components = [_mNSCalendar components:units fromDate:date];
	[components setLeapMonth:YES];
	
	outDateTime.mDay = (i8_t)[components day];
	outDateTime.mMonth = (i8_t)[components month];
	outDateTime.mYear = (i32_t)[components year];
	
	outDateTime.mHour = (i8_t)[components hour];
	outDateTime.mMinute = (i8_t)[components minute];
	outDateTime.mSecond = (i8_t)[components second];
	
	outDateTime.mDayOfWeek = (i8_t)[components weekday] - 2;
	if (outDateTime.mDayOfWeek < 0)
		outDateTime.mDayOfWeek += 7;
	
	outDateTime.mDayOfYear = (i16_t)[_mNSCalendar ordinalityOfUnit:NSCalendarUnitDay
                                                            inUnit:NSCalendarUnitYear
                                                           forDate:date];
	
	outDateTime.mWeekOfMonth = (i8_t)[components weekOfMonth];
	outDateTime.mWeekOfYear = (i8_t)[components weekOfYear];
}



void GrCalendar::toDateTime(GrDateTime &outDateTime) {

    toDateTime(mTimeStamp.milliseconds(), outDateTime);
}



void GrCalendar::toDateTimeStr(char *outStr, i32_t strSize) {

	if (outStr) {
		GrDateTime dateTime;
		toDateTime(dateTime);
		snprintf(outStr, strSize, "%04d-%02d-%02d %02d:%02d:%02d",
				dateTime.mYear, dateTime.mMonth, dateTime.mDay,
				dateTime.mHour, dateTime.mMinute, dateTime.mSecond);
	}
}



i8_t GrCalendar::daysInMonth(i8_t month, i32_t year) {
    
	if (month < 1 || month > 12)
		return 0;

	NSDateComponents *components = [[NSDateComponents alloc] init];
	[components setYear:year];
	[components setMonth:month];
	
	NSDate *date = [_mNSCalendar dateFromComponents:components];
	NSRange range = [_mNSCalendar rangeOfUnit:NSCalendarUnitDay inUnit:NSCalendarUnitMonth forDate:date];
	
	[components release];

	return (i8_t)range.length;
}



i16_t GrCalendar::daysInYear(i32_t year) {
    
	NSDateComponents *components = [[NSDateComponents alloc] init];
	[components setYear:year];
	[components setMonth:12];
	[components setDay:31];

	NSDate *date = [_mNSCalendar dateFromComponents:components];
	[components release];

	return  (i16_t)[_mNSCalendar ordinalityOfUnit:NSCalendarUnitDay
											  inUnit:NSCalendarUnitYear
											 forDate:date];
}



bool GrCalendar::isLeapYear(i32_t year) {

	return daysInMonth(2, year) == 29;
}
