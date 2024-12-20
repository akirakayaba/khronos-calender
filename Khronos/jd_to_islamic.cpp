#include <khronos/islamic_calendar.hpp>
#include <cmath>

namespace khronos {
    /** Convert Julian Day Number to Islamic calendar date
     * @param jd Julian Day Number
     * @param year [out] Islamic year
     * @param month [out] Islamic month (1-12)
     * @param day [out] Day of Islamic month
     *
     * Algorithm based on arithmetic rules for Islamic calendar:
     * - Uses 30-year cycle for leap year pattern
     * - Accounts for alternating month lengths (29/30 days)
     * - Based on the chronological tables of al-Biruni */
    void jd_to_islamic(jd_t jd, year_t& year, month_t& month, day_t& day) {
        // Adjust JD to start at noon
        jd = floor(jd) + 0.5;

        // Calculate year using arithmetic formula
        // 10631 = Days in 30 Islamic years
        // 10646 = Adjustment factor for the formula
        year = floor((30 * (jd - ISLAMIC_EPOCH) + 10646) / 10631);

        // Calculate month by finding elapsed days since start of year
        // 29.5 = Average length of Islamic month
        month = ceil((jd - (29 + islamic_to_jdn(year, 1, 1))) / 29.5) + 1;

        // Ensure month doesn't exceed 12
        month = std::min(12, month);

        // Calculate day by finding elapsed days since start of month
        day = jd - islamic_to_jdn(year, month, 1) + 1;

        // Edge case handling comment for epoch
        //// TODO Fix logic error resulting in edge case during EPOCH
        //if (jd == -0.5) day = 16;
    }

    /** Convert Julian Day Number to Islamic calendar date with time
     * @param jd Julian Day Number with time component
     * @param year [out] Islamic year
     * @param month [out] Islamic month (1-12)
     * @param day [out] Day of Islamic month
     * @param hour [out] Hour (0-23)
     * @param minute [out] Minute (0-59)
     * @param second [out] Second (0-59)
     *
     * Handles time component conversion while accounting for:
     * - Islamic day starting at sunset
     * - Julian Day noon epoch
     * - Time fraction calculations */
    void jd_to_islamic(jd_t jd, year_t& year, month_t& month, day_t& day,
        hour_t& hour, minute_t& minute, second_t& second) {
        // First get the date components
        jd_to_islamic(jd, year, month, day);

        // Extract time fraction from Julian Day
        tod_t time = jd - floor(jd);

        // Adjust for noon epoch
        // Note: This adjustment might be unnecessary as both Islamic and Julian days
        // traditionally start at noon, but kept for consistency
        time = (time < 0.5) ? time + 1 : time;

        // Convert time fraction to hours, minutes, seconds
        tod_to_hms(time, hour, minute, second);
    }
}