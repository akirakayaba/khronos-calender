/**	@file Hebrew_to_jd.cpp
    @author Garth Santor
    @date 2012-09-14
    Hebrew calendar conversion implementations.
    */
#include <khronos/hebrew_calendar.hpp>
namespace khronos {
    /** Convert Hebrew date object to Julian Day Number
     * @param g Hebrew calendar date object
     * @return Julian Day Number including time component */
    jd_t hebrew_to_jd(const Hebrew& g) {
        return hebrew_to_jd(g.year(), g.month(), g.day(), g.hour(), g.minute(), g.second());
    }

    /** Convert Hebrew calendar date to Julian Day Number (date only)
     * @param year Hebrew year
     * @param month Hebrew month (1-13)
     * @param day Day of month
     * @return Julian Day Number at noon
     *
     * Algorithm accounts for:
     * 1. Base epoch of Hebrew calendar
     * 2. Week delays based on rules
     * 3. Variable month lengths
     * 4. Year type (regular or leap) */
    jd_t hebrew_to_jdn(year_t year, month_t month, day_t day) {
        // Start with the Hebrew epoch
        jd_t jdn = HEBREW_EPOCH;

        // Add postponements based on rules of the Hebrew calendar
        jdn += hebrew_delay_of_week(year);
        jdn += hebrew_delay_in_adjacent_year(year) + day + 1;

        // Handle months before Tishri (month 7)
        if (month < 7) {
            // Add days for all months from Tishri to end of year
            for (month_t i = 7; i <= hebrew_months_in_year(year); ++i) {
                jdn += hebrew_days_in_month(year, i);
            }
            // Add days for months from start of year to target month
            for (month_t i = 1; i < month; ++i) {
                jdn += hebrew_days_in_month(year, i);
            }
        }
        // Handle months from Tishri onwards
        else {
            // Add days for months from Tishri to target month
            for (month_t i = 7; i < month; ++i) {
                day_t d = hebrew_days_in_month(year, i);
                jdn += d;
            }
        }
        return jdn;
    }

    /** Convert Hebrew date to Julian Day (date only)
     * @param year Hebrew year
     * @param month Hebrew month (1-13)
     * @param day Day of month
     * @return Julian Day Number
     * Note: Hebrew days start at noon, aligning with Julian Day start */
    jd_t hebrew_to_jd(year_t year, month_t month, day_t day) {
        return hebrew_to_jdn(year, month, day); // No +0.5 needed as Hebrew days start at noon
    }

    /** Convert Hebrew date and time to Julian Day
     * @param year Hebrew year
     * @param month Hebrew month (1-13)
     * @param day Day of month
     * @param hour Hour (0-23)
     * @param minute Minute (0-59)
     * @param second Second (0-59)
     * @return Julian Day Number with time fraction
     *
     * Handles time component conversion while accounting for:
     * - Hebrew days starting at noon
     * - Julian Day noon epoch alignment
     */
    jd_t hebrew_to_jd(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second) {
        // Get the Julian Day Number for the date
        jd_t jd = hebrew_to_jdn(year, month, day);

        // Convert time components to day fraction
        tod_t time = tod(hour, minute, second);

        // Adjust for noon epoch
        // If time is after noon (>= 0.5), subtract a day to align with Hebrew calendar day start
        time = (time >= 0.5) ? time - 1 : time;

        // Combine date and time components
        return jd + time;
    }
}