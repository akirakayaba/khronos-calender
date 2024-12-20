/**	@file Islamic_to_jd.cpp
    @author Garth Santor
    @date 2013-09-19
    Islamic calendar conversion implementations.
    */

#include <khronos/islamic_calendar.hpp>
#include <cmath>

namespace khronos {
    /** Convert Islamic date object to Julian Day Number
     * @param g Islamic calendar date object
     * @return Julian Day Number including time component
     * Convenience function that extracts components and calls detailed conversion */
    jd_t islamic_to_jd(const Islamic& g) {
        return islamic_to_jd(g.year(), g.month(), g.day(), g.hour(), g.minute(), g.second());
    }

    /** Convert Islamic date to Julian Day Number (date only)
     * @param year Islamic year
     * @param month Islamic month (1-12)
     * @param day Day of month
     * @return Julian Day Number for noon of given date
     *
     * Algorithm based on arithmetic rules of Islamic calendar:
     * - Each year has 354 or 355 days
     * - Months alternate between 29 and 30 days
     * - Leap years add one day to last month
     * - Uses floor((3 + 11 * year) / 30) for leap year calculation */
    jd_t islamic_to_jdn(double year, double month, double day) {
        return day +                           // Days in current month
            ceil(29.5 * (month - 1)) +     // Days in completed months of current year
            (year - 1) * 354 +             // Days in completed years
            floor((3 + 11 * year) / 30) +  // Leap day adjustments
            ISLAMIC_EPOCH - 1;             // Adjust to Islamic epoch
    }

    /** Convert Islamic date to Julian Day (date only)
     * @param year Islamic year
     * @param month Islamic month (1-12)
     * @param day Day of month
     * @return Julian Day Number
     * Wrapper for islamic_to_jdn with integer parameters */
    jd_t islamic_to_jd(year_t year, month_t month, day_t day) {
        return islamic_to_jdn(year, month, day);
    }

    /** Convert Islamic date and time to Julian Day
     * @param year Islamic year
     * @param month Islamic month (1-12)
     * @param day Day of month
     * @param hour Hour (0-23)
     * @param minute Minute (0-59)
     * @param second Second (0-59)
     * @return Julian Day Number with time fraction
     *
     * Handles time component conversion while accounting for:
     * - Islamic days starting at sunset
     * - Julian Day noon epoch alignment
     * - Time fraction calculations */
    jd_t islamic_to_jd(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second) {
        // Get Julian Day Number for the date
        jd_t jd = islamic_to_jdn(year, month, day);

        // Convert time components to day fraction
        tod_t time = tod(hour, minute, second);

        // Adjust for noon epoch
        // If time is after noon (>= 0.5), subtract a day to align properly
        jd += (time >= 0.5) ? time - 1 : time;

        return jd;
    }
}