#pragma once
/**	@file khronos/hebrew_calendar.hpp
    @author Garth Santor
    @date 2013-09-26
    Hebrew calendar class.
    */

#include <String>
#include <khronos/hebrew_calendar.hpp>
#include <khronos/utility.hpp>
#include <khronos/calendar.hpp>
#include <khronos/timeofday.hpp>
#include <Khronos/def.hpp>
#include <khronos/gregorian_calendar.hpp>
#include <khronos/julian_day.hpp>

namespace khronos {
    /** Get name of Hebrew month */
    char const* hebrew_month_name(month_t month);

    /* Calendar calculation functions */
    /** Test if given Hebrew year is a leap year */
    bool is_hebrew_leapyear(year_t year);
    /** Get number of months in Hebrew year (12 or 13) */
    month_t hebrew_months_in_year(year_t year);
    /** Calculate delay of week for Hebrew calendar rules */
    day_t hebrew_delay_of_week(year_t year);
    /** Calculate delay based on adjacent years */
    day_t hebrew_delay_in_adjacent_year(year_t year);
    /** Get total number of days in Hebrew year */
    day_t hebrew_days_in_year(year_t year);
    /** Get number of days in specific Hebrew month */
    day_t hebrew_days_in_month(year_t year, month_t month);

    /** Hebrew to Julian Day conversion functions **/
    /** Convert Hebrew date to Julian Day Number (noon epoch) */
    jd_t hebrew_to_jdn(year_t year, month_t month, day_t day);
    /** Convert Hebrew date to Julian Day */
    jd_t hebrew_to_jd(year_t year, month_t month, day_t day);
    /** Convert Hebrew date and time to Julian Day */
    jd_t hebrew_to_jd(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second);

    /** Julian Day to Hebrew conversion functions */
    /** Convert Julian Day to Hebrew date */
    void jd_to_hebrew(jd_t jd, year_t& year, month_t& month, day_t& day);
    /** Convert Julian Day to Hebrew date and time */
    void jd_to_hebrew(jd_t jd, year_t& year, month_t& month, day_t& day, hour_t& hour, minute_t& minute, second_t& second);

    /** Hebrew Calendar class
     * Represents a complete date and time in the Hebrew calendar */
    class Hebrew {
        // Private member variables for date/time components
        year_t year_ = 0;
        month_t month_ = 0;
        day_t day_ = 0;
        hour_t hour_{ 0 };
        minute_t minute_{ 0 };
        second_t second_{ 0 };

    public:
        /** Constructors */
        /** Construct from Julian Day Number */
        Hebrew(jd_t jd);
        /** Construct from Julian Day object */
        Hebrew(Jd const& jd_o) : Hebrew(jd_o.jd()) {};
        /** Construct with current date/time */
        Hebrew(now_t inclTime = WTIMEOFDAY) : Hebrew(Jd(inclTime)) {};
        /** Construct from date components */
        Hebrew(year_t year, month_t month, day_t day) : year_(year), month_(month), day_(day) {}
        /** Construct from date and time components */
        Hebrew(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second)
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
        /** Stream output operator */
        friend std::ostream& operator<<(std::ostream& os, const Hebrew& date) { return os << date.to_string(); }
        /** Convert to string representation */
        std::string to_string() const;
    };

    /** Convert Hebrew date object to Julian Day */
    jd_t hebrew_to_jd(const Hebrew& g);

    /** Arithmetic operators */
    /** Add/subtract weeks */
    Hebrew operator+(const Hebrew& g, const weeks& daysToAdd);
    Hebrew operator-(const Hebrew& g, const weeks& daysToSubtract);
    /** Add/subtract days */
    Hebrew operator+(const Hebrew& g, const days& daysToAdd);
    Hebrew operator-(const Hebrew& g, const days& daysToSubtract);
    /** Add/subtract months */
    Hebrew operator + (Hebrew const& lhs, months const& rhs);
    Hebrew operator - (Hebrew const& lhs, months const& rhs);
    /** Add/subtract years */
    Hebrew operator + (Hebrew const& lhs, years const& rhs);
    Hebrew operator - (Hebrew const& lhs, years const& rhs);

    // Commented out comparison operator
    //bool operator ==(Hebrew const& lhs, Gregorian const& rhs);
}