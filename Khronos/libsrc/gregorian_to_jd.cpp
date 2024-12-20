/*
khronos\gregorian_to_jdn.cpp
(c) Garth Santor
Created: 2015-09-22
Last Updated: 2015-09-22
Khronos library 'gregorian::to_jdn' implementation.
*/

#include <khronos/gregorian_calendar.hpp>
#include <khronos/timeofday.hpp>

namespace khronos {
    /** Convert hours, minutes, and seconds to fraction of a day
     * @param hour Hours (0-23)
     * @param minute Minutes (0-59)
     * @param second Seconds (0-59)
     * @return Fraction of day (0.0 to 1.0) representing the time
     * Example: 12:00:00 = 0.5, 06:00:00 = 0.25
     */
    double tod(int hour, int minute, double second) {
        // Convert to fraction of a day by:
        // 1. Convert all units to seconds
        // 2. Divide by seconds per day to get fraction
        return (hour * 3600 + minute * 60 + second) / SECONDS_PER_DAY;
    }

    /** Convert time of day fraction back to hours, minutes, and seconds
     * @param tod Time of day as fraction (0.0 to 1.0)
     * @param hours [out] Hour component (0-23)
     * @param minutes [out] Minute component (0-59)
     * @param seconds [out] Second component (0-59)
     */
    void tod_to_hms(const tod_t tod, hour_t& hours, minute_t& minutes, second_t& seconds) {
        // Convert fraction of day to total seconds, rounded to nearest second
        long long secondsInDay = static_cast<long long>(floor(tod * 24 * 60 * 60 + 0.5));

        // Extract hours (add 12 to adjust for noon-based Julian Day)
        hours = static_cast<hour_t>(secondsInDay / (60.0 * 60.0)) + 12;
        hours %= 24;  // Normalize to 24-hour clock

        // Extract minutes using modulo arithmetic
        minutes = static_cast<minute_t>(utility::mod(static_cast<double>(secondsInDay / 60.0), 60));

        // Extract seconds using modulo arithmetic
        seconds = static_cast<minute_t>(utility::mod(static_cast<double>(secondsInDay), 60));
    }

    /** Convert Gregorian date object to Julian Day Number
     * @param g Gregorian date object
     * @return Julian Day Number including fractional part for time of day
     */
    jd_t gregorian_to_jd(const Gregorian& g) {
        return gregorian_to_jd(g.year(), g.month(), g.day(), g.hour(), g.minute(), g.second());
    }

    /** Convert Gregorian date components to Julian Day Number (date only)
     * @param year Astronomical year number (1 = 1 CE, 0 = 1 BCE, -1 = 2 BCE, etc.)
     * @param month Month (1-12)
     * @param dayOfMonth Day of month (1-31)
     * @return Julian Day Number for midnight of given date
     * Uses the formula from Richards, E. G. (2013) in Calendrical Calculations
     */
    jd_t gregorian_to_jd(year_t year, month_t month, day_t dayOfMonth) {
        // Handle special case for Gregorian epoch
        if (year == 1 && month == 1 && dayOfMonth == 1) return GREGORIAN_EPOCH;

        // Algorithm to convert Gregorian date to Julian Day Number
        // Shift month to start from March (month 3)
        long long a = (14 - month) / 12;
        // Adjust year for shifted month and add 4800 years
        long long y = year + 4800 - a;
        // Calculate adjusted month (March = 0, April = 1, etc.)
        long long m = month + 12 * a - 3;

        // Apply formula:
        // JDN = day + (153m + 2)/5 + 365y + y/4 - y/100 + y/400 - 32045
        // Where:
        // - 153m + 2)/5 accounts for varying month lengths
        // - y/4 - y/100 + y/400 handles leap year rules
        // - 32045 is a constant offset
        // - 0.5 adjusts for noon-based Julian Days
        return dayOfMonth + (153 * m + 2) / 5 + 365 * y + y / 4 - y / 100 + y / 400 - 32045 - 0.5;
    }

    /** Convert Gregorian date and time components to Julian Day Number
     * @param year Astronomical year number
     * @param month Month (1-12)
     * @param dayOfMonth Day of month (1-31)
     * @param hours Hours (0-23)
     * @param minutes Minutes (0-59)
     * @param seconds Seconds (0-59)
     * @return Julian Day Number including fractional part for time of day
     */
    jd_t gregorian_to_jd(year_t year, month_t month, day_t dayOfMonth, hour_t hours, minute_t minutes, second_t seconds) {
        // Get Julian Day Number for the date at noon
        jd_t jd = gregorian_to_jd(year, month, dayOfMonth) + 0.5;

        // Convert time components to day fraction and adjust for noon-based JDN
        jd_t time_fraction = tod(hours, minutes, seconds) - 0.5;  // Subtract 0.5 to align with midnight

        // Combine integer and fractional parts
        jd += time_fraction;
        return jd;
    }
}