#pragma once
/**	@file khronos/Islamic_calendar.hpp
    @author Garth Santor
    @date 2013-09-19
    Islamic calendar class and functions.
    */

#include <khronos/calendar.hpp>
#include <khronos/def.hpp>
#include <khronos/timeofday.hpp>
#include <khronos/julian_day.hpp>

namespace khronos {
    /** Test if given Islamic year is a leap year
     * Uses 30-year cycle with 11 leap years */
    bool is_islamic_leapyear(year_t year);

    /** Get name of Islamic month (1-12) */
    char const* islamic_month_name(month_t month);

    /** Calculate number of days in Islamic month
     * Odd-numbered months have 30 days
     * Even-numbered months have 29 days
     * Last month (12) has 30 days in leap years */
    day_t days_in_month_islamic(month_t month, bool isLeapYear);

    /** Islamic to Julian Day conversion functions */
    /** Convert Islamic date to Julian Day Number (noon-based) */
    jd_t islamic_to_jdn(double year, double month, double day);
    /** Convert Islamic date to Julian Day */
    jd_t islamic_to_jd(year_t year, month_t month, day_t day);
    /** Convert Islamic date and time to Julian Day */
    jd_t islamic_to_jd(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second);

    /** Julian Day to Islamic conversion functions */
    /** Convert Julian Day to Islamic date */
    void jd_to_islamic(jd_t jd, year_t& year, month_t& month, day_t& day);
    /** Convert Julian Day to Islamic date and time */
    void jd_to_islamic(jd_t jd, year_t& year, month_t& month, day_t& day, hour_t& hour, minute_t& minute, second_t& second);

    /** Islamic Calendar class
     * Represents a complete date and time in the Islamic calendar system */
    class Islamic {
        // Private member variables for date/time components
        year_t year_ = 0;      // Default to year 0
        month_t month_ = 0;    // Default to month 0
        day_t day_ = 0;        // Default to day 0
        hour_t hour_ = 0;      // Default to midnight
        minute_t minute_ = 0;  // Default to 0 minutes
        second_t second_ = 0;  // Default to 0 seconds
    public:
        /** Constructors */
        /** Construct from Julian Day Number */
        Islamic(jd_t jd);
        /** Construct from Julian Day object */
        Islamic(Jd const& jd) : Islamic(jd.jd()) {};
        /** Construct with current date/time */
        Islamic(now_t includeTime = WTIMEOFDAY) : Islamic(Jd(includeTime)) {};
        /** Construct from date components */
        Islamic(year_t year, month_t month, day_t day) : year_(year), month_(month), day_(day) {}
        /** Construct from date and time components */
        Islamic(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second)
            : year_(year), month_(month), day_(day), hour_(hour), minute_(minute), second_(second) {}

        /** Conversion operators */
        /** Convert to Julian Day */
        operator Jd() const;

        /** Accessor methods */
        constexpr year_t year() const { return year_; }
        constexpr month_t month() const { return month_; }
        constexpr day_t day() const { return day_; }
        constexpr hour_t hour() const { return hour_; }
        constexpr minute_t minute() const { return minute_; }
        constexpr second_t second() const { return second_; }

        /** String representation */
        friend std::ostream& operator<<(std::ostream& os, const Islamic& date) { return os << date.to_string(); }
        std::string to_string() const;
    };

    /** Convert Islamic date object to Julian Day */
    jd_t islamic_to_jd(const Islamic& g);

    /** Calculate day of week for Islamic date
     * @return 0=Sunday, 1=Monday, etc. */
    day_t day_of_week(day_t q, month_t m, year_t K);

    /** Arithmetic operators */
    /** Add/subtract weeks */
    Islamic operator+(const Islamic& g, const weeks& daysToAdd);
    Islamic operator-(const Islamic& g, const weeks& daysToSubtract);
    /** Add/subtract days */
    Islamic operator+(const Islamic& g, const days& daysToAdd);
    Islamic operator-(const Islamic& g, const days& daysToSubtract);
    /** Add/subtract months */
    Islamic operator+(Islamic const& dt, months const& n);
    Islamic operator-(Islamic const& dt, months const& n);
    /** Add/subtract years */
    Islamic operator+(Islamic const& dt, years const& n);
    Islamic operator-(Islamic const& dt, years const& n);
}