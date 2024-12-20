/**	@file Jdn.cpp
    @author Garth Santor
    @date 2012-09-16
    Date and time library to_string method implementations.
    */

#include <khronos/julian_day.hpp>
#include <khronos/gregorian_calendar.hpp>
#include <format>
#include <String>
#include <sstream>

namespace khronos {
    /** Convert Julian Date to Julian Day Number
     * @param jd Julian Date with fractional part
     * @return Julian Day Number (integer part of Julian Date)
     *
     * Adjusts for noon epoch of Julian Day by adding 0.5 before flooring
     * This ensures the JDN changes at midnight rather than noon */
    jd_t jd_to_jdn(jd_t jd) {
        return std::floor(jd + 0.5);  // Add 0.5 to round to nearest whole number, since JD starts at noon
    }

    /** Default constructor
     * Creates a Julian Date object representing the current date and time
     * Uses system clock and converts from local time */
    Jd::Jd() {
        // Get the current time in UTC
        time_t utcTime = time(NULL);

        // Convert to local time struct
        struct tm tmLocal;
        localtime_s(&tmLocal, &utcTime);

        // Convert local time components to Julian Date
        jd_value = gregorian_to_jd(
            year_t(tmLocal.tm_year + 1900),        // Year (tm_year is years since 1900)
            month_t(tmLocal.tm_mon + 1),           // Month (tm_mon is 0-based)
            day_t(tmLocal.tm_mday),                // Day
            hour_t(tmLocal.tm_hour),               // Hour
            minute_t(tmLocal.tm_min),              // Minute
            second_t(tmLocal.tm_sec)               // Second
        );
    }

    /** Constructor with specific Julian Date value
     * @param jd Julian Date to initialize with */
    Jd::Jd(jd_t jd) : jd_value(jd) {}

    /** Constructor with time inclusion flag
     * @param flag WTIMEOFDAY to include time, NOTIMEOFDAY for date only
     * Creates Julian Date for current date, optionally including time */
    Jd::Jd(now_t flag) {
        // Get current time
        time_t utcTime = time(NULL);
        struct tm tmLocal;
        localtime_s(&tmLocal, &utcTime);

        if (flag == WTIMEOFDAY) {
            // Include time of day
            jd_value = gregorian_to_jd(
                year_t(tmLocal.tm_year + 1900), month_t(tmLocal.tm_mon + 1), day_t(tmLocal.tm_mday),
                hour_t(tmLocal.tm_hour), minute_t(tmLocal.tm_min), second_t(tmLocal.tm_sec));
        }
        else {
            // Date only, no time component
            jd_value = gregorian_to_jd(
                year_t(tmLocal.tm_year + 1900), month_t(tmLocal.tm_mon + 1), day_t(tmLocal.tm_mday));
        }
    }

    /** Calculate difference between two Julian Dates
     * @return Number of days between dates (including fractional part) */
    double Jd::operator-(Jd& other) {
        return this->jd_value - other.jd_value;
    }

    /** Commented out old stream output operator
    std::ostream& operator<<(std::ostream& os, const Jd& jd) {
        os << "Julian Date: " << jd.jd_value;
        return os;
    }*/

    /** Convert Julian Date to string representation
     * @return String in format "JD <value>" */
    std::string Jd::to_string() const {
        return "JD " + std::format("{}", jd_value);
    }

    /** Stream output operator for Julian Date
     * Uses to_string() method for consistent formatting */
    std::ostream& operator << (std::ostream& os, Jd const& jd) {
        return os << jd.to_string();
    }

    /** Calculate day of week from Julian Date
     * @param jd Julian Date
     * @return Day of week (0=Sunday through 6=Saturday)
     *
     * Uses the fact that Julian Day 0 was a Monday,
     * so adding 0.5 and taking mod 7 gives day of week */
    civil_weekday_codes_long day_of_week(const jd_t& jd) {
        return static_cast<civil_weekday_codes_long>(utility::mod((jd + 0.5), 7));
    }
}