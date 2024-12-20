#include <khronos/hebrew_calendar.hpp>
namespace khronos {
    /** Convert Julian Day Number to Hebrew calendar date
     * @param jd Julian Day Number
     * @param year [out] Hebrew calendar year
     * @param month [out] Hebrew calendar month (1-13, depending on year type)
     * @param day [out] Day of Hebrew month
     *
     * Algorithm adapted from "Calendrical Calculations"
     * The Hebrew calendar is lunisolar, with years having 12 or 13 months
     */
    void jd_to_hebrew(jd_t jd, year_t& year, month_t& month, day_t& day) {
        // Adjust JD to start at midnight
        jd = floor(jd) + 0.5;

        // Approximate the Hebrew year using a fixed ratio
        // 98496.0/35975351.0 approximates the length of the Hebrew year
        int count = static_cast<int>(floor((jd - HEBREW_EPOCH) * 98496.0 / 35975351.0));
        year = count - 1;  // Initial estimate of the year

        // Refine the year estimate by checking forward
        int i = count;
        while (jd >= hebrew_to_jdn(i, 7, 1)) {  // Check against Tishri 1 (Jewish New Year)
            i++;
            year++;
        }

        // Determine if we're before or after Tishri (month 7)
        // The Hebrew year starts in Tishri (month 7), not Nisan (month 1)
        int first = (jd < hebrew_to_jdn(year, 1, 1)) ? 7 : 1;
        month = first;

        // Find the correct month by stepping through until we exceed the target date
        i = first;
        while (jd > hebrew_to_jdn(year, i, hebrew_days_in_month(year, i))) {
            i++;
            month++;
        }

        // Calculate the day within the month
        // Subtract the JDN of the first day of the month and add 1
        day = static_cast<day_t>(floor(jd - hebrew_to_jdn(year, month, 1)) + 1);
    }

    /** Convert Julian Day Number to Hebrew calendar date with time
     * @param jd Julian Day Number with time component
     * @param year [out] Hebrew calendar year
     * @param month [out] Hebrew calendar month
     * @param day [out] Day of Hebrew month
     * @param hour [out] Hour (0-23)
     * @param minute [out] Minute (0-59)
     * @param second [out] Second (0-59)
     *
     * Note: Hebrew calendar days begin at sunset, but this implementation
     * uses astronomical time (days beginning at noon) for consistency
     */
    void jd_to_hebrew(jd_t jd, year_t& year, month_t& month, day_t& day,
        hour_t& hour, minute_t& minute, second_t& second) {
        // First get the date components
        jd_to_hebrew(jd, year, month, day);

        // Extract the time portion of the Julian Day
        tod_t time = jd - floor(jd);

        // Note: Both Julian Days and Hebrew calendar traditionally start at noon
        // This adjustment might be unnecessary but maintains consistency
        time = (time < 0.5) ? time + 1 : time;

        // Convert the time of day to hours, minutes, seconds
        tod_to_hms(time, hour, minute, second);
    }
}