/**	@file Hebrew.cpp
    @author Garth Santor
    @date 2013-10-20

    Hebrew calendar class implementation.
    */

#include <khronos/hebrew_calendar.hpp>
#include <sstream>
#include <iomanip>
    //#include "khronos/calendar.hpp"

namespace khronos {
    /** Get the name of a Hebrew month
     * @param month Month number (1-13)
     * @return Name of the month in Hebrew calendar */
    char const* hebrew_month_name(month_t month) {
        return civil::h_month_name(month);
    }

    /** Determine if a Hebrew year is a leap year
     * @param year Hebrew year
     * @return true if leap year, false otherwise
     * Uses the 19-year Metonic cycle: 7 leap years in every 19 years */
    bool is_hebrew_leapyear(year_t year) {
        return utility::mod(7 * year + 1, 19) < 7;
    }

    /** Get number of months in a Hebrew year
     * @param year Hebrew year
     * @return 13 for leap years, 12 for regular years */
    month_t hebrew_months_in_year(year_t year) {
        return is_hebrew_leapyear(year) ? 13 : 12;
    }

    /** Calculate the delay of week for Hebrew calendar
     * @param year Hebrew year
     * @return Days to delay the start of the year
     * Part of the complex rules determining when the Hebrew year begins */
    day_t hebrew_delay_of_week(year_t year) {
        month_t month = static_cast<month_t>(floor((235 * year - 234) / 19.0));  // Metonic cycle calculation
        month_t parts = 12084 + 13753 * month;  // Molad calculation
        day_t day = static_cast<day_t>((month * 29) + floor(parts / 25920.0));
        return (utility::mod(3 * (day + 1), 7) < 3) ? day + 1 : day;  // Apply postponement rules
    }

    /** Calculate delays between adjacent years
     * @param year Hebrew year
     * @return Number of days to delay based on adjacent years
     * Ensures valid intervals between consecutive years */
    day_t hebrew_delay_in_adjacent_year(year_t year) {
        day_t last = hebrew_delay_of_week(year - 1);
        day_t present = hebrew_delay_of_week(year);
        day_t next = hebrew_delay_of_week(year + 1);
        day_t days = (next - present) == 356 ? 2 : 0;
        return (next - present) != 356 && (present - last) == 382 ? 1 : days;
    }

    /** Calculate the number of days in a Hebrew year
     * @param year Hebrew year
     * @return Number of days in the specified year */
    day_t hebrew_days_in_year(year_t year) {
        return static_cast<day_t>(hebrew_to_jdn(year + 1, 7, 1) - hebrew_to_jdn(year, 7, 1));
    }

    /** Calculate the number of days in a Hebrew month
     * @param year Hebrew year
     * @param month Month number (1-13)
     * @return Number of days in the specified month
     * Hebrew months alternate between 29 and 30 days with some adjustments */
    day_t hebrew_days_in_month(year_t year, month_t month) {
        // Fixed 29-day months
        if (month == 2 || month == 4 || month == 6 || month == 10 || month == 13) {
            return 29;
        }
        // Special case for month 12 in non-leap years
        else if (month == 12 && !is_hebrew_leapyear(year)) {
            return 29;
        }
        // Special case for month 8 (Marcheshvan) - variable length
        else if (month == 8 && utility::mod(hebrew_days_in_year(year), 10) != 5) {
            return 29;
        }
        // Special case for month 9 (Kislev) - variable length
        else if (month == 9 && utility::mod(hebrew_days_in_year(year), 10) == 3) {
            return 29;
        }
        // Default case - 30 days
        else {
            return 30;
        }
    }

    /** Constructor from Julian Day Number */
    Hebrew::Hebrew(jd_t jd) {
        jd_to_hebrew(jd, year_, month_, day_, hour_, minute_, second_);
    }

    /** Convert Hebrew date to Julian Day Number */
    Hebrew::operator Jd() const {
        return Jd(hebrew_to_jd(year_, month_, day_, hour_, minute_, second_));
    };

    /** Add days to Hebrew date */
    Hebrew operator+(const Hebrew& g, const days& daysToAdd) {
        jd_t jd = hebrew_to_jd(g);
        jd += daysToAdd.count;
        return Hebrew(jd);
    }

    /** Subtract days from Hebrew date */
    Hebrew operator-(const Hebrew& g, const days& daysToSubtract) {
        jd_t jd = hebrew_to_jd(g);
        jd -= daysToSubtract.count;
        return Hebrew(jd);
    }

    /** Add weeks to Hebrew date */
    Hebrew operator+(const Hebrew& g, const weeks& weeksToAdd) {
        jd_t jd = hebrew_to_jd(g);
        jd += weeksToAdd.count * 7;
        return Hebrew(jd);
    }

    /** Subtract weeks from Hebrew date */
    Hebrew operator-(const Hebrew& g, const weeks& weeksToSubtract) {
        jd_t jd = hebrew_to_jd(g);
        jd -= weeksToSubtract.count * 7;
        return Hebrew(jd);
    }

    /** Add months to Hebrew date
     * Handles month overflow and year transitions */
    Hebrew operator + (Hebrew const& jul, months const& month) {
        year_t y = jul.year() + month.count / 12;
        month_t m = jul.month() + month.count % 12;
        long long adjust = (m - 1) / 12 + (m - 12) / 12;
        y += adjust;
        m -= static_cast<month_t>(adjust * 12);
        day_t d = std::min(jul.day(), hebrew_days_in_month(m, is_hebrew_leapyear(y)));
        return Hebrew(y, m, d, jul.hour(), jul.minute(), jul.second());
    }

    /** Subtract months from Hebrew date
     * Handles month underflow and year transitions */
    Hebrew operator - (Hebrew const& jul, months const& months) {
        year_t y = jul.year() - months.count / 12;
        month_t m = jul.month() - months.count % 12;
        int adjust = (m - 1) / 12 - (m - 12) / 12;
        y -= adjust;
        m += adjust * 12;
        day_t d = std::min(jul.day(), hebrew_days_in_month(m, is_hebrew_leapyear(y)));
        return Hebrew(y, m, d, jul.hour(), jul.minute(), jul.second());
    }

    /** Add years to Hebrew date
     * Handles leap year transitions */
    Hebrew operator + (Hebrew const& jul, years const& years) {
        year_t y = static_cast<year_t>(jul.year() + years.count);
        month_t m = jul.month();
        day_t d = std::min(jul.day(), hebrew_days_in_month(m, is_hebrew_leapyear(y)));
        return Hebrew(y, m, d, jul.hour(), jul.minute(), jul.second());
    }

    /** Subtract years from Hebrew date
     * Handles leap year transitions */
    Hebrew operator - (Hebrew const& jul, years const& years) {
        year_t y = static_cast<year_t>(jul.year() - years.count);
        month_t m = jul.month();
        day_t d = std::min(jul.day(), hebrew_days_in_month(m, is_hebrew_leapyear(y)));
        return Hebrew(y, m, d, jul.hour(), jul.minute(), jul.second());
    }

    /** Convert Hebrew date to string representation
     * Format: "Month Day Year, HH:MM:SS am/pm" */
    std::string Hebrew::to_string() const {
        using namespace civil;
        std::stringstream ss;

        ss << hebrew_month_name(month_) << " " << day_ << " " << year_ << ", ";

        // Format time in 12-hour format
        hour_t formattedHour = (hour_ % 12);
        formattedHour = (formattedHour == 0) ? 12 : formattedHour;
        ss << formattedHour << ":";
        ss << std::setfill('0') << std::setw(2) << minute_ << ":";
        ss << std::setfill('0') << std::setw(2) << second_ << " ";

        std::string meridiem = (hour_ < 12) ? "am" : "pm";
        ss << meridiem;

        return ss.str();
    }
}