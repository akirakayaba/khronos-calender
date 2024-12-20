#pragma once

/**	@file khronos/julian_calendar.hpp
    @author Garth Santor
    @date 2013-09-19

    Julian calendar functions and class declaration.
    */

#include <khronos/def.hpp>
#include <khronos/calendar.hpp>
#include <khronos/julian_day.hpp>
#include <khronos/gregorian_calendar.hpp>

namespace khronos {
    class Julian;

    /** User-defined literal for BC years
     * Example: 44_BC converts to astronomical year -43 */
    constexpr year_t operator "" _BC(unsigned long long year) {
        return static_cast<year_t>((year * -1) + 1);
    }

    /** Julian calendar epoch (noon, January 1, 4713 BCE) */
    const double JULIAN_EPOCH = 1'721'423.5;

    /** Test if given year is a leap year in Julian calendar
     * In Julian calendar, years divisible by 4 are leap years */
    bool is_julian_leapyear(year_t year);

    /** Get number of days in specified Julian month
     * @param month Month number (1-12)
     * @param isLeapYear Whether year is a leap year */
    day_t julian_days_in_month(month_t month, bool isLeapYear);

    /** Get full name of Julian month
     * @param month Month number (1-12) */
    constexpr char const* julian_month_name(month_t month) {
        return civil::month_name_long(month);
    }

    /** Get abbreviated name of Julian month
     * @param month Month number (1-12) */
    constexpr char const* julian_short_month_name(month_t month) {
        return civil::month_name_short(month);
    }

    /** Julian to Julian Day conversion functions */
    jd_t julian_to_jd(year_t year, month_t month, day_t day);
    jd_t julian_to_jd(year_t year, month_t month, day_t day,
        hour_t hour, minute_t minute, second_t second);
    jd_t julian_to_jd(Julian& julian);

    /** Julian Day to Julian date conversion functions */
    void jd_to_julian(jd_t jd, year_t& year, month_t& month, day_t& day);
    void jd_to_julian(jd_t jd, year_t& year, month_t& month, day_t& day,
        hour_t& hour, minute_t& minute, second_t& second);

    /** Julian Calendar class
     * Represents a complete date and time in the Julian calendar system */
    class Julian {
        // Private member variables for date/time components
        year_t year_ = 0;
        month_t month_ = 0;
        day_t day_ = 0;
        hour_t hour_ = 0;
        minute_t minute_ = 0;
        second_t second_ = 0;

    public:
        /** Constructors */
        /** Convert from Gregorian date */
        Julian(const Gregorian& gregorian) : Julian(Jd(gregorian)) {}

        /** Create with current date/time */
        Julian(now_t isCurrTime = WTIMEOFDAY) : Julian(Jd(isCurrTime)) {}

        /** Create from Julian Day Number */
        Julian(jd_t jd);

        /** Create from Julian Day object */
        Julian(Jd const& jd_o) : Julian(jd_o.jd()) {};

        /** Create from date components */
        Julian(year_t year, month_t month, day_t day)
            : year_(year), month_(month), day_(day) {};

        /** Create from date and time components */
        Julian(year_t year, month_t month, day_t day,
            hour_t hour, minute_t minute, second_t second)
            : year_(year), month_(month), day_(day),
            hour_(hour), minute_(minute), second_(second) {};

        /** Conversion operators */
        /** Convert to Julian Day */
        operator Jd() const;

        /** Convert to Gregorian date */
        operator Gregorian() const;

        /** Accessor methods */
        constexpr year_t  year() const { return year_; }
        constexpr month_t month() const { return month_; }
        constexpr day_t day() const { return day_; }
        constexpr hour_t hour() const { return hour_; }
        constexpr minute_t minute() const { return minute_; }
        constexpr second_t second() const { return second_; }

        /** Convert to string representation */
        std::string to_string() const;
    };

    // Commented out arithmetic operators
    /*Julian operator+(const Julian& julian, const days& d);
    Julian operator-(const Julian& julian, const days& d);*/

    // Commented out comparison operators
    //bool operator==(Gregorian& g, Julian& j);
    //bool operator==(const Julian& lhs, const Julian& rhs);

    /** Arithmetic operators */
    /** Add/subtract months */
    Julian operator + (Julian const& jul, months const& month);
    Julian operator - (Julian const& jul, months const& month);

    /** Add/subtract years */
    Julian operator + (Julian const& jul, years const& years);
    Julian operator - (Julian const& jul, years const& years);

    /** Stream output operator */
    std::ostream& operator << (std::ostream& os, Julian const& gregorian);

    // Commented out comparison operators
    /*bool operator<(const Gregorian& lhs, const Jd& rhs);
    bool operator>=(const Jd& lhs, const Gregorian& rhs);
    bool operator>(const Jd& lhs, const Gregorian& rhs);*/

    /** Element accessor functions */
    year_t year(const Julian j);
    month_t month(const Julian j);
    day_t day(const Julian j);
    hour_t hour(const Julian j);
    minute_t minute(const Julian j);
    second_t second(const Julian j);
}