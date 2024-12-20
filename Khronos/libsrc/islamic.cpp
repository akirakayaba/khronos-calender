/**	@file Islamic.cpp
    @author Garth Santor
    @date 2013-09-20

    Islamic calendar class implementation.
    */

#include <khronos/islamic_calendar.hpp>
#include<khronos/def.hpp>
#include <iostream>
#include <sstream>
#include <cmath>
#include <iomanip>

namespace khronos {
    /** Determine if given Islamic year is a leap year
     * @param year Islamic year
     * @return true if leap year, false otherwise
     * Uses the 30-year cycle where 11 years are leap years */
    bool is_islamic_leapyear(year_t year) {
        return (11 * year + 14) % 30 < 11;
    }

    /** Get the name of an Islamic month
     * @param month Month number (1-12)
     * @return Month name string */
    char const* islamic_month_name(month_t month) {
        return civil::i_month_name(month);
    }

    /** Calculate days in an Islamic month
     * @param month Month number (1-12)
     * @param isLeapYear Whether the year is a leap year
     * @return Number of days in the month
     * Odd months have 30 days, even months have 29 days
     * Last month (12) has 30 days in leap years */
    day_t days_in_month_islamic(month_t month, bool isLeapYear) {
        return (month % 2 == 1 || (month == 12 && isLeapYear)) ? 30 : 29;
    }

    /** Constructor from Julian Day Number */
    Islamic::Islamic(jd_t jd) {
        jd_to_islamic(jd, year_, month_, day_, hour_, minute_, second_);
    }

    /** Convert Islamic date to Julian Day */
    Islamic::operator Jd() const {
        return Jd(islamic_to_jd(year_, month_, day_, hour_, minute_, second_));
    }

    /** Add days to Islamic date */
    Islamic operator+(const Islamic& g, const days& daysToAdd) {
        jd_t jd = islamic_to_jd(g);
        jd += daysToAdd.count;
        return Islamic(jd);
    }

    /** Subtract days from Islamic date */
    Islamic operator-(const Islamic& g, const days& daysToSubtract) {
        jd_t jd = islamic_to_jd(g);
        jd -= daysToSubtract.count;
        return Islamic(jd);
    }

    /** Add weeks to Islamic date */
    Islamic operator+(const Islamic& g, const weeks& weeksToAdd) {
        jd_t jd = islamic_to_jd(g);
        jd += weeksToAdd.count * 7;
        return Islamic(jd);
    }

    /** Subtract weeks from Islamic date */
    Islamic operator-(const Islamic& g, const weeks& weeksToSubtract) {
        jd_t jd = islamic_to_jd(g);
        jd -= weeksToSubtract.count * 7;
        return Islamic(jd);
    }

    // Previous implementations commented out
    /*
    Earlier versions of month/year arithmetic operators
    Kept for reference but replaced by improved versions below
    */

    /** Add months to Islamic date
     * Handles month overflow and year transitions
     * Adjusts for varying month lengths */
    Islamic operator+(Islamic const& dt, months const& n) {
        // Calculate new year accounting for complete years in months
        year_t year = dt.year() + n.count / 12;
        // Calculate new month accounting for remaining months
        month_t month = dt.month() + n.count % 12;

        // Adjust for month overflow
        int adjust = (month - 1) / 12 + (month - 12) / 12;
        year += adjust;
        month -= 12 * adjust;

        // Ensure day is valid for new month
        day_t day = std::min(dt.day(), days_in_month_islamic(month, is_islamic_leapyear(year)));
        return Islamic(year, month, day, dt.hour(), dt.minute(), dt.second());
    }

    /** Subtract months from Islamic date
     * Handles month underflow and year transitions
     * Adjusts for varying month lengths */
    Islamic operator-(Islamic const& dt, months const& n) {
        year_t year = dt.year() - n.count / 12;
        month_t month = dt.month() - n.count % 12;

        // Adjust for month underflow
        int adjust = (month - 1) / 12 - (month - 12) / 12;
        year -= adjust;
        month += 12 * adjust;

        day_t day = std::min(dt.day(), days_in_month_islamic(month, year));
        return Islamic(year, month, day, dt.hour(), dt.minute(), dt.second());
    }

    /** Add years to Islamic date
     * Handles leap year transitions
     * Adjusts last month of leap year if necessary */
    Islamic operator+(Islamic const& dt, years const& n) {
        year_t year = static_cast<year_t>(dt.year() + n.count);
        // Special handling for last day of leap year
        day_t day = (dt.month() == 12 && dt.day() == 30 && !is_islamic_leapyear(year)) ? 29 : dt.day();
        return Islamic(year, dt.month(), day, dt.hour(), dt.minute(), dt.second());
    }

    /** Subtract years from Islamic date
     * Handles leap year transitions
     * Adjusts last month of leap year if necessary */
    Islamic operator-(Islamic const& dt, years const& n) {
        year_t year = static_cast<year_t>(dt.year() - n.count);
        // Special handling for last day of leap year
        day_t day = (dt.month() == 12 && dt.day() == 30 && !is_islamic_leapyear(year)) ? 29 : dt.day();
        return Islamic(year, dt.month(), day, dt.hour(), dt.minute(), dt.second());
    }

    /** Calculate day of week
     * @param q Day of month
     * @param m Month
     * @param y Year
     * @return Day of week (0-6, 0=Sunday) */
    day_t day_of_week(day_t q, month_t m, year_t y) {
        jd_t j = islamic_to_jdn(y, m, q);
        int i{ 1 };
        if (m < 2)i++;
        return utility::mod(j + i, 7);
    }

    /** Convert Islamic date to string
     * Format: "DayOfWeek, Month Day Year, HH:MM:SS am/pm" */
    std::string Islamic::to_string() const {
        using namespace civil;
        std::stringstream ss;

        // Format date components
        ss << islamic_day_name(day_of_week(day_, month_, year_)) << ", "
            << islamic_month_name(month_) << " " << day_ << " " << year_ << ", ";

        // Format time in 12-hour format with leading zeros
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