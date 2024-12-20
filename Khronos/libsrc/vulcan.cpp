/** @file vulcan.cpp
    Vulcan calendar class implementation.
*/

#include <khronos/vulcan_calendar.hpp>
#include <khronos/gregorian_calendar.hpp>
#include <khronos/calendar.hpp>
#include <khronos/julian_day.hpp>
#include <stdexcept>
#include <cmath>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

namespace khronos {
    /** Commented out default constructor implementation
    // Default constructor with current date/time conversion
    Vulcan::Vulcan() {...} */

    /** Constructor from Julian Day Number
     * Converts JD to Vulcan calendar date and time */
    Vulcan::Vulcan(jd_t jd) {
        jd_to_vulcan(jd, year_, month_, day_, hour_, minute_, second_);
    }

    /** Get name of Vulcan month
     * @param month Month number in Vulcan calendar */
    char const* vulcan_month_name(month_t month) {
        return civil::v_month_name(month);
    }

    /** Determine if given year is a Vulcan leap year
     * @param year Vulcan year
     * @return true if leap year, false otherwise
     * Vulcan leap years occur every 4 years */
    bool is_vulcan_leap_year(year_t year) {
        year = std::abs(year);
        return (year % 4 == 0);
    }

    /** Calculate number of days in Vulcan year
     * @param year Vulcan year
     * @return 366 for leap years, 365 for regular years */
    day_t vulcan_days_in_year(year_t year) {
        return is_vulcan_leap_year(year) ? 366 : 365;
    }

    /** Get number of days in Vulcan month
     * @return Always 21 (Vulcan months have fixed length) */
    day_t vulcan_days_in_month() {
        return 21;
    }

    /** Convert Vulcan date to Julian Day */
    Vulcan::operator Jd() const {
        return vulcan_to_jd(year_, month_, day_, hour_, minute_, second_);
    }

    /** Date arithmetic operators */
    /** Add days to Vulcan date */
    Vulcan operator+(const Vulcan& g, const days& daysToAdd) {
        jd_t jd = vulcan_to_jd(g);
        jd += daysToAdd.count;
        return Vulcan(jd);
    }

    /** Subtract days from Vulcan date */
    Vulcan operator-(const Vulcan& g, const days& daysToSubtract) {
        jd_t jd = vulcan_to_jd(g);
        jd -= daysToSubtract.count;
        return Vulcan(jd);
    }

    /** Add weeks to Vulcan date */
    Vulcan operator+(const Vulcan& g, const weeks& weeksToAdd) {
        jd_t jd = vulcan_to_jd(g);
        jd += weeksToAdd.count * 7;
        return Vulcan(jd);
    }

    /** Subtract weeks from Vulcan date */
    Vulcan operator-(const Vulcan& g, const weeks& weeksToSubtract) {
        jd_t jd = vulcan_to_jd(g);
        jd -= weeksToSubtract.count * 7;
        return Vulcan(jd);
    }

    /** Add months to Vulcan date
     * Handles month overflow and year transitions
     * Preserves time components */
    Vulcan operator+(const Vulcan& lhs, const months& rhs) {
        year_t year = lhs.year() + rhs.count / 12;
        month_t month = lhs.month() + rhs.count % 12;
        int adjust = (month - 1) / 12 + (month - 12) / 12;
        year += adjust;
        month -= adjust * 12;
        day_t day = static_cast<int>(std::min(lhs.day(), vulcan_days_in_month()));

        return Vulcan(year, month, day, lhs.hour(), lhs.minute(), lhs.second());
    }

    /** Subtract months from Vulcan date
     * Handles month underflow and year transitions
     * Preserves time components */
    Vulcan operator-(const Vulcan& lhs, const months& rhs) {
        year_t year = lhs.year() - rhs.count / 12;
        month_t month = lhs.month() - rhs.count % 12;
        int adjust = (month - 1) / 12 - (month - 12) / 12;
        year -= adjust;
        month += adjust * 12;
        day_t day = static_cast<int>(std::min(lhs.day(), vulcan_days_in_month()));

        return Vulcan(year, month, day, lhs.hour(), lhs.minute(), lhs.second());
    }

    /** Add years to Vulcan date
     * Handles leap year transitions */
    Vulcan operator+(const Vulcan& lhs, const years& rhs) {
        year_t year = static_cast<year_t>(lhs.year() + rhs.count);
        month_t month = lhs.month();
        day_t day = static_cast<int>((month == 2 && lhs.day() == 29 && !is_vulcan_leap_year(year)) ? 28 : lhs.day());

        return Vulcan(year, month, day, lhs.hour(), lhs.minute(), lhs.second());
    }

    /** Subtract years from Vulcan date
     * Handles leap year transitions */
    Vulcan operator-(const Vulcan& lhs, const years& rhs) {
        year_t year = static_cast<year_t>(lhs.year() - rhs.count);
        month_t month = lhs.month();
        day_t day = static_cast<int>((month == 2 && lhs.day() == 28 && !is_vulcan_leap_year(year)) ? 28 : lhs.day());

        return Vulcan(year, month, day, lhs.hour(), lhs.minute(), lhs.second());
    }

    /** Convert Vulcan date to string
     * Format: "Month Day, Year HH:MM:SS am/pm" */
    std::string Vulcan::to_string() const {
        using namespace civil;
        std::stringstream ss;

        // Format date
        ss << vulcan_month_name(month_) << day_ << ", " << year_;

        // Format time in 12-hour format
        hour_t formattedHour = (hour_ % 12);
        formattedHour = (formattedHour == 0) ? 12 : formattedHour;
        ss << formattedHour << ":";
        ss << std::setfill('0') << std::setw(2) << minute_ << ":";
        ss << std::setfill('0') << std::setw(2) << second_ << " ";

        // Add AM/PM indicator
        std::string meridiem = (hour_ < 12) ? "am" : "pm";
        ss << meridiem;

        return ss.str();
    }
}