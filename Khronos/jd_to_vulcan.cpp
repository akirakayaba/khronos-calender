#include <khronos/vulcan_calendar.hpp>
#include <iostream>
#include <cmath>

namespace khronos {
    /** Vulcan calendar constants for time conversion */
    //const double VULCAN_EPOCH = 173651.6;  // JD of Vulcan epoch Z'at 1, 1
    /** Earth days in one Vulcan year */
    const double DAYS_PER_YEAR = 266.4;
    /** Earth days in one Vulcan month */
    const double DAYS_PER_MONTH = 21.0;
    /** Vulcan hours in one Vulcan day */
    const double HOURS_PER_DAY = 18.0;
    /** Vulcan minutes in one Vulcan hour */
    const double MINUTES_PER_HOUR = 54.0;
    /** Vulcan seconds in one Vulcan minute */
    const double SECONDS_PER_MINUTE = 54.0;

    /** Calculate number of days in a Vulcan year
     * @param year Vulcan year (unused parameter as all years have same length)
     * @return Number of Earth days in a Vulcan year */
    double vulcan_days_in_year(year_t /*year*/) {
        return DAYS_PER_YEAR;
    }

    /** Convert Julian Day to Vulcan date (date only)
     * @param jd Julian Day Number
     * @param year [out] Vulcan year
     * @param month [out] Vulcan month (1-based)
     * @param day [out] Vulcan day (1-based)
     *
     * Algorithm:
     * 1. Calculate days since Vulcan epoch
     * 2. Determine year by iterative subtraction of year lengths
     * 3. Calculate month by subtracting month lengths
     * 4. Remaining days give day of month */
    void jd_to_vulcan(jd_t jd, year_t& year, month_t& month, day_t& day) {
        // Calculate total days since Vulcan epoch
        jd_t days_since_epoch = jd - VULCAN_EPOCH;

        // Initialize year based on whether date is before or after epoch
        year = (days_since_epoch >= 0) ? 1 : -1;

        // Iteratively subtract year lengths until less than one year remains
        while (std::abs(days_since_epoch) >= vulcan_days_in_year(year)) {
            days_since_epoch -= (days_since_epoch > 0 ? 1 : -1) * vulcan_days_in_year(year);
            year += (days_since_epoch > 0) ? 1 : -1;
        }

        // Calculate month by subtracting month lengths
        month = 1;
        while (days_since_epoch >= vulcan_days_in_month()) {
            days_since_epoch -= vulcan_days_in_month();
            ++month;
        }

        // Remaining days plus 1 gives day of month
        day = static_cast<day_t>(days_since_epoch + 1);
    }

    /** Convert Julian Day to Vulcan date and time
     * @param jd Julian Day Number with fractional part
     * @param year [out] Vulcan year
     * @param month [out] Vulcan month
     * @param day [out] Vulcan day
     * @param hours [out] Vulcan hours (0-17)
     * @param minutes [out] Vulcan minutes (0-53)
     * @param seconds [out] Vulcan seconds (0-53)
     *
     * Process:
     * 1. Extract integer part for date conversion
     * 2. Convert fractional part to Vulcan time units
     * 3. Handle cascading time unit conversions */
    void jd_to_vulcan(jd_t jd, year_t& year, month_t& month, day_t& day,
        hour_t& hours, minute_t& minutes, second_t& seconds) {
        // Convert integer part to date
        jd_to_vulcan(std::floor(jd), year, month, day);

        // Get fractional part of day
        double fractional_day = jd - std::floor(jd);

        // Convert to Vulcan hours (18-hour day)
        hours = static_cast<hour_t>(fractional_day * HOURS_PER_DAY);
        fractional_day -= hours / HOURS_PER_DAY;

        // Convert remainder to Vulcan minutes (54-minute hour)
        minutes = static_cast<minute_t>(fractional_day * (HOURS_PER_DAY * MINUTES_PER_HOUR));
        fractional_day -= minutes / (HOURS_PER_DAY * MINUTES_PER_HOUR);

        // Convert final remainder to Vulcan seconds (54-second minute)
        seconds = static_cast<second_t>(std::round(fractional_day *
            (HOURS_PER_DAY * MINUTES_PER_HOUR * SECONDS_PER_MINUTE)));
    }
}