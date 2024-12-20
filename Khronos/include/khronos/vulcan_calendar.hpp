#pragma once
/** @file vulcan.hpp
    Vulcan calendar class and functions.
*/

#include <khronos/calendar.hpp>
#include <khronos/julian_day.hpp>
#include <khronos/def.hpp>
#include <type_traits>
#include <ctime>

namespace khronos {
    /** Get number of days in a Vulcan month
     * Vulcan calendar uses fixed 21-day months */
    day_t vulcan_days_in_month();

    /** Get name of Vulcan month
     * @param month Month number in Vulcan calendar */
    const char* vulcan_month_name(month_t month);

    /** Conversion functions between Vulcan calendar and Julian Day */
    // Commented out original declaration
    //jd_t vulcan_to_jd(year_t year, month_t month, day_t day);

    /** Convert Vulcan date to Julian Day
     * @param vulcanYear Vulcan year
     * @param vulcanMonth Vulcan month
     * @param vulcanDay Vulcan day */
    double vulcan_to_jd(year_t vulcanYear, month_t vulcanMonth, day_t vulcanDay);

    /** Convert Vulcan date and time to Julian Day
     * @param vulcanYear Vulcan year
     * @param vulcanMonth Vulcan month (1-based)
     * @param vulcanDay Vulcan day (1-based)
     * @param vulcanHour Hour (0-23)
     * @param vulcanMinute Minute (0-59)
     * @param vulcanSecond Second (0-59) */
    double vulcan_to_jd(year_t vulcanYear, month_t vulcanMonth, day_t vulcanDay,
        hour_t vulcanHour, minute_t vulcanMinute, second_t vulcanSecond);

    /** Convert Julian Day to Vulcan date */
    void jd_to_vulcan(jd_t jd, year_t& year, month_t& month, day_t& day);

    /** Convert Julian Day to Vulcan date and time */
    void jd_to_vulcan(jd_t jd, year_t& year, month_t& month, day_t& day,
        hour_t& hour, minute_t& minute, second_t& second);

    /** Vulcan Calendar class
     * Represents dates in the Vulcan calendar system
     * Uses 21-day months */
    class Vulcan {
        // Private member variables for date/time components
        year_t year_ = 0;      // Vulcan year
        month_t month_ = 0;    // Vulcan month (1-based)
        day_t day_ = 0;        // Day of month (1-based)
        hour_t hour_ = 0;      // Hour (0-23)
        minute_t minute_ = 0;  // Minute (0-59)
        second_t second_ = 0;  // Second (0-59)

    public:
        /** Constructors */
        /** Create from Julian Day Number */
        Vulcan(jd_t jd);
        /** Create from Julian Day object */
        Vulcan(Jd const& jd) : Vulcan(jd.jd()) {};
        /** Create with current date/time */
        Vulcan(now_t includeTime = WTIMEOFDAY) : Vulcan(Jd(includeTime)) {};
        /** Create from date components */
        Vulcan(year_t year, month_t month, day_t day)
            : year_(year), month_(month), day_(day) {}
        /** Create from date and time components */
        Vulcan(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second)
            : year_(year), month_(month), day_(day), hour_(hour), minute_(minute), second_(second) {}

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
        friend std::ostream& operator<<(std::ostream& os, const Vulcan& date)
        {
            return os << date.to_string();
        }
        std::string to_string() const;
    };

    /** Convert Vulcan date object to Julian Day */
    jd_t vulcan_to_jd(const Vulcan& g);

    /** Arithmetic operators */
    /** Add/subtract weeks */
    Vulcan operator+(const Vulcan& g, const weeks& daysToAdd);
    Vulcan operator-(const Vulcan& g, const weeks& daysToSubtract);
    /** Add/subtract days */
    Vulcan operator+(const Vulcan& g, const days& daysToAdd);
    Vulcan operator-(const Vulcan& g, const days& daysToSubtract);
    /** Add/subtract months */
    Vulcan operator+(Vulcan const& dt, months const& n);
    Vulcan operator-(Vulcan const& dt, months const& n);
    /** Add/subtract years */
    Vulcan operator+(Vulcan const& dt, years const& n);
    Vulcan operator-(Vulcan const& dt, years const& n);
}