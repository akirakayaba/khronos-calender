/*
khronos\jdn_to_gregorian.cpp
(c) Garth Santor
Created: 2015-09-22
Last Updated: 2015-09-22
Khronos library 'gregorian::from_jdn' implementation.
*/

#include <khronos/gregorian_calendar.hpp>
#include <cmath>

namespace khronos
{
    /** Convert Julian Day Number to Gregorian date (date only)
     * @param jd Julian Day Number
     * @param year [out] Astronomical year (-4714 to present)
     * @param month [out] Month (1-12)
     * @param day [out] Day of month (1-31)
     *
     * Algorithm based on Richards E.G. (2013) in "Calendrical Calculations"
     * Handles conversion from JDN back to Gregorian calendar date components
     */
    void jd_to_gregorian(jd_t jd, year_t& year, month_t& month, day_t& day) {
        // Special case handling for Gregorian calendar epoch (January 1, 1 CE)
        if (jd == GREGORIAN_EPOCH) {
            year = 1;
            month = 1;
            day = 1;
            return;
        }

        // Adjust JD to start at midnight
        jd = floor(jd - 0.5) + 0.5;

        // Convert JD to Gregorian date using algorithm
        long long j = static_cast<long long>(jd + 0.5) + 32044;  // Add offset to align with Gregorian epoch
        long long g = j / 146097;                                // Number of complete Gregorian cycles (400 years)
        long long dg = j % 146097;                              // Days remaining after complete cycles
        long long c = (dg / 36524 + 1) * 3 / 4;                // Number of complete centuries within cycle
        long long dc = dg - c * 36524;                         // Days remaining after centuries
        long long b = dc / 1461;                               // Number of complete 4-year cycles
        long long db = dc % 1461;                              // Days remaining after 4-year cycles
        long long a = (db / 365 + 1) * 3 / 4;                 // Number of complete years within 4-year cycle
        long long da = db - a * 365;                          // Days remaining after years

        // Calculate year, accounting for offset from astronomical year 0
        long long y = g * 400 + c * 100 + b * 4 + a;

        // Calculate month using the reversed month formula
        long long m = (da * 5 + 308) / 153 - 2;

        // Final calculations for year, month, and day
        year = y - 4800 + (m + 2) / 12;    // Adjust year based on month overflow
        month = (m + 2) % 12 + 1;          // Convert to standard month numbering (1-12)
        day = static_cast<day_t>(da - (m + 4) * 153 / 5 + 123);  // Calculate day of month
    }

    /** Convert Julian Day Number to Gregorian date and time
     * @param jd Julian Day Number (including fractional part for time)
     * @param year [out] Astronomical year
     * @param month [out] Month (1-12)
     * @param day [out] Day of month (1-31)
     * @param hour [out] Hour (0-23)
     * @param minute [out] Minute (0-59)
     * @param second [out] Second (0-59.999)
     *
     * Handles both date and time components of the Julian Day Number
     */
    void jd_to_gregorian(jd_t jd, year_t& year, month_t& month, day_t& day,
        hour_t& hour, minute_t& minute, second_t& second) {
        // First convert the integer part to get the date
        jd_to_gregorian(jd, year, month, day);

        // Extract fractional part of the day
        double fractional_day = jd - std::floor(jd - 0.5) - 0.5;  // Adjust for noon-based JDN

        // Convert fractional day to seconds
        double seconds_of_day = fractional_day * SECONDS_PER_DAY;

        // Extract hours
        hour = static_cast<hour_t>(std::floor(seconds_of_day / 3600.0));
        seconds_of_day -= hour * 3600.0;

        // Extract minutes
        minute = static_cast<minute_t>(std::floor(seconds_of_day / 60.0));
        seconds_of_day -= minute * 60.0;

        // Extract seconds (rounded to milliseconds for precision)
        second = static_cast<second_t>(std::round(seconds_of_day * 1000.0) / 1000.0);

        // Handle time component overflows
        if (second >= 60.0) {
            second -= 60.0;
            minute++;
        }
        if (minute >= 60) {
            minute -= 60;
            hour++;
        }
        if (hour >= 24) {
            jd += 1.0;  // Roll over to next day
            jd_to_gregorian(jd, year, month, day);  // Recalculate date
            hour -= 24;  // Adjust hours
        }
    }
}