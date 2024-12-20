/**	@file Julian_to_jd.cpp
    @author Garth Santor
    @date 2012-09-14
    Date and time library Julian conversion implementations.
    */

#include <khronos/julian_calendar.hpp>

namespace khronos {
    /** Convert Julian calendar date and time to Julian Day Number
     * @param year Julian year (negative for BCE)
     * @param month Month (1-12)
     * @param day Day of month (1-31)
     * @param hour Hour (0-23)
     * @param minute Minute (0-59)
     * @param second Second (0-59)
     * @return Julian Day Number with fractional part for time
     *
     * Combines date conversion with time fraction calculation */
    jd_t julian_to_jd(year_t year, month_t month, day_t day,
        hour_t hour, minute_t minute, second_t second) {
        // Convert time to day fraction
        tod_t time = tod(hour, minute, second);
        // Add time fraction to date's Julian Day
        return julian_to_jd(year, month, day) + time;
    }

    /** Convert Julian calendar date to Julian Day Number
     * @param year Julian year
     * @param month Month (1-12)
     * @param day Day of month
     * @return Julian Day Number
     *
     * Algorithm based on Jean Meeus' "Astronomical Algorithms"
     * Steps:
     * 1. Shift months so March is month 1
     * 2. Adjust year for shifted months
     * 3. Calculate JDN using shifted values
     * 4. Include -0.5 to align with astronomical day start */
    jd_t julian_to_jd(year_t year, month_t month, day_t day) {
        // Step 1: Adjust month to start from March (month 3)
        long long a = (14 - month) / 12;

        // Step 2: Adjust year for shifted month and add 4800 years
        long long y = year + 4800 - a;

        // Step 3: Calculate adjusted month (March = 0, April = 1, etc.)
        long long m = month + 12 * a - 3;

        // Step 4: Apply formula:
        // JDN = day + (153m + 2)/5 + 365y + y/4 - 32083.5
        // Where:
        // - (153m + 2)/5 accounts for varying month lengths
        // - 365y counts regular years
        // - y/4 adds leap days
        // - 32083.5 adjusts epoch and includes -0.5 for astronomical day
        return day + (153 * m + 2) / 5 + 365 * y + y / 4 - 32083.5;
    }

    /** Convert Julian calendar object to Julian Day Number
     * @param julian Julian calendar date object
     * @return Julian Day Number
     *
     * Convenience function that extracts components from Julian object
     * and calls detailed conversion function */
    jd_t julian_to_jd(Julian const& julian) {
        return julian_to_jd(julian.year(), julian.month(), julian.day(),
            julian.hour(), julian.minute(), julian.second());
    }
}