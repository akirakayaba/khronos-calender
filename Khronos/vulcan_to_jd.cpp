#include <Khronos/vulcan_calendar.hpp>

namespace khronos {
    /** Vulcan calendar constants for date/time conversion */
    //const double VULCAN_EPOCH_JD = 173651.6; // JD of Vulcan epoch Z'at 1, 1
    /** Number of Earth days in a Vulcan year */
    const double DAYS_PER_YEAR = 266.4;
    /** Number of Earth days in a Vulcan month */
    const double DAYS_PER_MONTH = 21.0;
    /** Number of Vulcan hours in a Vulcan day */
    const double HOURS_PER_DAY = 18.0;
    /** Number of Vulcan minutes in a Vulcan hour */
    const double MINUTES_PER_HOUR = 54.0;
    /** Number of Vulcan seconds in a Vulcan minute */
    const double SECONDS_PER_MINUTE = 54.0;

    /** Convert Vulcan date object to Julian Day
     * @param g Vulcan date object
     * @return Julian Day Number */
    jd_t vulcan_to_jd(const Vulcan& g) {
        return vulcan_to_jd(g.year(), g.month(), g.day(), g.hour(), g.minute(), g.second());
    }

    /** Convert Vulcan date and time to Julian Day
     * @param vulcanYear Vulcan year
     * @param vulcanMonth Vulcan month (1-based)
     * @param vulcanDay Vulcan day (1-based)
     * @param vulcanHour Vulcan hour (0-17)
     * @param vulcanMinute Vulcan minute (0-53)
     * @param vulcanSecond Vulcan second (0-53)
     * @return Julian Day Number
     *
     * Algorithm:
     * 1. Calculate total days from years since epoch
     * 2. Add days from completed months
     * 3. Add days in current month
     * 4. Add fractional day from time components */
    double vulcan_to_jd(year_t vulcanYear, month_t vulcanMonth, day_t vulcanDay,
        hour_t vulcanHour, minute_t vulcanMinute, second_t vulcanSecond) {
        // Calculate days from complete years
        double totalDays = (vulcanYear - 1) * DAYS_PER_YEAR;

        // Add days from complete months in current year
        totalDays += (vulcanMonth - 1) * DAYS_PER_MONTH;

        // Add days from current month
        totalDays += (vulcanDay - 1);

        // Convert Vulcan time units to fractional Earth days
        // Hour fraction = vulcanHour / 18.0
        // Minute fraction = vulcanMinute / (18.0 * 54.0)
        // Second fraction = vulcanSecond / (18.0 * 54.0 * 54.0)
        totalDays += (vulcanHour / HOURS_PER_DAY) +
            (vulcanMinute / (HOURS_PER_DAY * MINUTES_PER_HOUR)) +
            (vulcanSecond / (HOURS_PER_DAY * MINUTES_PER_HOUR * SECONDS_PER_MINUTE));

        // Add total days to Vulcan epoch to get Julian Date
        double julianDate = VULCAN_EPOCH + totalDays;
        return julianDate;
    }

    /** Convert Vulcan date to Julian Day (date only)
     * @param vulcanYear Vulcan year
     * @param vulcanMonth Vulcan month
     * @param vulcanDay Vulcan day
     * @return Julian Day Number at start of Vulcan day */
    double vulcan_to_jd(year_t vulcanYear, month_t vulcanMonth, day_t vulcanDay) {
        return vulcan_to_jd(vulcanYear, vulcanMonth, vulcanDay, 0, 0, 0);
    }
}