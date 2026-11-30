//
//  GrTimeStamp.h
//  GrLib
//
//  Created by Roald Christesen on 17.11.15.
//

/**
 *  @brief Time Stamp.
 *
 *  GrTimeStamp stores a single time stamp and provides functionality to compute differences and calculate durations between timestamps.
 *  This class is useful for accurately measuring time intervals and managing chronological data.
 */


#ifndef __GrTimeStamp_h__
#define __GrTimeStamp_h__

#include "Gr.h"
#include "GrString.h"


class GrCalendar;


class GrTimeStamp {
	
	friend class GrCalendar;

private:
	gr_time_t mValue;
	
public:
	GrTimeStamp() noexcept { now(); }
	GrTimeStamp(gr_time_t value) noexcept { mValue = value; }
	~GrTimeStamp() noexcept {}
	

    virtual void print(FILE *stream = stdout) const {
        fprintf(stream, "GrTimeStamp: %lld\n", mValue);
    }

    
	// Operator overloading
	
    GrTimeStamp& operator = (const gr_time_t v) { this->setValue(v); return *this; }
    GrTimeStamp& operator = (const GrTimeStamp &ts) { this->set(ts); return *this; }

	bool operator == (const GrTimeStamp &ts) const { return mValue == ts.mValue; }
    bool operator == (const gr_time_t v) const { return mValue == v; }
	bool operator != (const GrTimeStamp &ts) const { return mValue != ts.mValue; }
	bool operator < (const GrTimeStamp &ts) const { return mValue < ts.mValue; }
	bool operator <= (const GrTimeStamp &ts) const { return mValue <= ts.mValue; }
	bool operator > (const GrTimeStamp &ts) const { return mValue > ts.mValue; }
	bool operator >= (const GrTimeStamp &ts) const { return mValue >= ts.mValue; }

	
	GrTimeStamp operator + (const GrTimeStamp &ts) const { return GrTimeStamp(mValue + ts.mValue); }
	GrTimeStamp operator + (gr_time_t v) const { return GrTimeStamp(mValue + v); }
	GrTimeStamp operator - (const GrTimeStamp &ts) const { return GrTimeStamp(mValue - ts.mValue); }
	GrTimeStamp operator - (gr_time_t v) const { return GrTimeStamp(mValue - v); }

	
	GrTimeStamp& operator += (const GrTimeStamp &ts) { mValue += ts.mValue; return *this; }
	GrTimeStamp& operator += (gr_time_t v) { mValue += v; return *this; }
	GrTimeStamp& operator -= (const GrTimeStamp &ts) { mValue -= ts.mValue; return *this; }
	GrTimeStamp& operator -= (gr_time_t v) { mValue -= v; return *this; }

	

	gr_time_t milliseconds() const noexcept { return mValue; }
	r64_t seconds() const noexcept { return GR_MILLISECONDS_TO_SECONDS(mValue); }
	r64_t minutes() const noexcept { return GR_MILLISECONDS_TO_MINUTES(mValue); }
	r64_t hours() const noexcept { return GR_MILLISECONDS_TO_HOURS(mValue); }
	r64_t days() const noexcept { return GR_MILLISECONDS_TO_DAYS(mValue); }
	r64_t weeks() const noexcept { return GR_MILLISECONDS_TO_WEEKS(mValue); }

	
	void now() noexcept;
	
	void setValue(gr_time_t value) noexcept { mValue = value; }
	void set(const GrTimeStamp &ts) noexcept { mValue = ts.mValue; }
	void set(GrCalendar *calendar) noexcept;
	
	void setDistance(GrTimeStamp &ts) noexcept {
		mValue = ts.mValue > mValue ? ts.mValue - mValue : mValue - ts.mValue;
	}
	void add(GrTimeStamp &ts) noexcept { mValue += ts.mValue; }
	void sub(GrTimeStamp &ts) noexcept { mValue -= ts.mValue; }

	void setMilliseconds(gr_time_t milliseconds) noexcept { mValue = milliseconds; }
	void setSeconds(r64_t seconds) noexcept { mValue = (gr_time_t)(GR_SECONDS_TO_MILLISECONDS(seconds)); }
	void setMinutes(r64_t minutes) noexcept { mValue = (gr_time_t)(GR_MINUTES_TO_MILLISECONDS(minutes)); }
	void setHours(r64_t hours) noexcept { mValue = (gr_time_t)(GR_HOURS_TO_MILLISECONDS(hours)); }
	void setDays(r64_t days) noexcept { mValue = (gr_time_t)(GR_DAYS_TO_MILLISECONDS(days)); }
	void setWeeks(r64_t weeks) noexcept { mValue = (gr_time_t)(GR_WEEKS_TO_MILLISECONDS(weeks)); }
	
	
	void addMilliseconds(gr_time_t milliseconds) noexcept { mValue += milliseconds; }
	void addSeconds(r64_t seconds) noexcept { mValue += GR_SECONDS_TO_MILLISECONDS(seconds); }
	void addMinutes(r64_t minutes) noexcept { mValue += GR_MINUTES_TO_MILLISECONDS(minutes); }
	void addHours(r64_t hours) noexcept { mValue += GR_HOURS_TO_MILLISECONDS(hours); }
	void addDays(r64_t days) noexcept { mValue += GR_DAYS_TO_MILLISECONDS(days); }
	void addWeeks(r64_t weeks) noexcept { mValue += GR_WEEKS_TO_MILLISECONDS(weeks); }
	
	void yesterday() noexcept { addDays(-1); }
	void tomorrow() noexcept { addDays(1); }

    gr_time_t measure() noexcept { GrTimeStamp t; return t.mValue - mValue; }

    /**
     *  @brief Get the elapsed time as timestamp value.
     */
    gr_time_t elapsed() noexcept { return Gr::timeStamp() - mValue; }

    /**
     *  @brief Get the elapsed time in seconds.
     */
    r64_t elapsedSeconds() noexcept { return GR_MILLISECONDS_TO_SECONDS(elapsed()); }

	void toStr(char *outStr, i32_t strSize) const noexcept;
    void toString(GrString &outString) const noexcept;

    static void currentTimeToStr(char *outStr, i32_t strSize) noexcept;
    static void timeStampToStr(gr_time_t time, char *outStr, i32_t strSize) noexcept;
};


#endif  /* __GrTimeStamp_h__ */
