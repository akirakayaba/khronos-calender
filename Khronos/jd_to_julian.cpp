/*
khronos\jdn_to_gregorian.cpp
(c) Rahul Krishna Vihar
Created: 2023-10-22
Last Updated: 2023-10-22
Khronos library 'julian::from_jdn' implementation.
*/

#include <khronos/julian_calendar.hpp>

namespace khronos {
    /** Convert Julian Day Number to Julian calendar date and time
     * @param jd Julian Day Number with time component
     * @param year [out] Julian year (negative for BCE)
     * @param month [out] Month (1-12)
     * @param day [out] Day of month (1-31)
     * @param hour [out] Hour (0-23)
     * @param minute [out] Minute (0-59)
     * @param second [out] Second (0-59)
     *
     * Handles both date and time components:
     * 1. Extracts date using jd_to_julian
     * 2. Extracts time of day using modulo and conversion */
    void jd_to_julian(jd_t jd, year_t& year, month_t& month, day_t& day,
        hour_t& hour, minute_t& minute, second_t& second) {
        // First convert the integer part to get the date
        jd_to_julian(jd, year, month, day);

        // Extract time of day as fraction of a day
        tod_t tod = utility::mod(jd, 1);

        // Convert time fraction to hours, minutes, seconds
        tod_to_hms(tod, hour, minute, second);
    }

    /** Convert Julian Day Number to Julian calendar date
     * @param jd Julian Day Number
     * @param year [out] Julian year
     * @param month [out] Month (1-12)
     * @param day [out] Day of month (1-31)
     *
     * Algorithm from Jean Meeus' "Astronomical Algorithms"
     * Follows these steps:
     * 1. Adjust JD to start at midnight by adding 0.5
     * 2. Add 1524 to shift epoch
     * 3. Calculate year using 365.25 days per year
     * 4. Calculate month using 30.6001 days per month
     * 5. Adjust for month and year boundaries */
    void jd_to_julian(jd_t jd, year_t& year, month_t& month, day_t& day) {
        // Step 1: Adjust JD to start at midnight
        long long a = static_cast<long long>(floor(jd + 0.5));

        // Step 2: Add 1524 to shift to Julian epoch
        long long b = a + 1524;

        // Step 3: Calculate approximate year
        long long c = static_cast<long long>(floor((b - 122.1) / 365.25));

        // Step 4: Calculate days in completed years
        long long d = static_cast<long long>(floor(365.25 * c));

        // Step 5: Calculate approximate month
        long long e = static_cast<long long>(floor((b - d) / 30.6001));

        // Step 6: Convert to actual month number (1-12)
        // Adjust for the fact that month 1 is March in the algorithm
        month = static_cast<month_t>(floor(e < 14 ? e - 1 : e - 13));

        // Step 7: Calculate year, adjusting for month > 2 (March)
        year = static_cast<year_t>(floor(month > 2 ? c - 4716 : c - 4715));

        // Step 8: Calculate day of month
        day = static_cast<day_t>(b - d - floor(30.6001 * e));
    }
}