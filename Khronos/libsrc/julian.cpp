/**	@file Julian.cpp
    @author Garth Santor
    @date 2013-09-19

    Julian calendar class implementation.
    */

#include <khronos/julian_calendar.hpp>
#include <iomanip>
#include <sstream>
namespace khronos {

    /** Constructor from Julian Day Number
     * Converts JD to Julian calendar date and time */
    Julian::Julian(jd_t jd) {
        jd_to_julian(jd, year_, month_, day_, hour_, minute_, second_);
    }

    /** Stream output operator for Julian date */
    std::ostream& operator<<(std::ostream& os, Julian const& julian) {
        os << julian.to_string();
        return os;
    }

    /** Convert Julian date to string
     * Format: "DayOfWeek, Month Day Year AD/BC, HH:MM:SS am/pm" */
    std::string Julian::to_string() const {
        using namespace civil;
        std::stringstream ss;

        // Format day of week and month
        ss << day_name(day_of_week(julian_to_jd(year_, month_, day_))) << ", ";
        ss << month_name_long(month_) << " ";
        ss << day_ << " ";

        // Handle BCE/CE notation
        std::string commonEraNotation = (year_ > 0) ? "AD" : "BC";
        year_t adjustedYear = (year_ > 0) ? year_ : -year_ + 1;

        ss << adjustedYear << " ";
        ss << commonEraNotation << ", ";

        // Format time in 12-hour format with leading zeros
        hour_t formattedHour = (hour_ % 12);
        formattedHour = (formattedHour == 0) ? 12 : formattedHour;
        ss << formattedHour << ":";
        ss << std::setfill('0') << std::setw(2) << minute_ << ":";
        ss << std::setfill('0') << std::setw(2) << second_ << " ";

        std::string meridiem = (hour_ < 12) ? "am" : "pm";
        ss << meridiem;

        return ss.str();
    }

    /** Test if year is a Julian leap year
     * In Julian calendar, every 4th year is a leap year */
    bool is_julian_leapyear(year_t year) { return year % 4 == 0; }

    /** Get number of days in Julian month */
    day_t julian_days_in_month(month_t month, bool isLeapYear) {
        return civil::days_in_month(month, isLeapYear);
    }

    /** Convert Julian date to Julian Day object */
    Julian::operator Jd() const {
        return Jd(julian_to_jd(year_, month_, day_, hour_, minute_, second_));
    }

    /** Convert Julian to Gregorian date */
    Julian::operator Gregorian() const {
        return Gregorian(julian_to_jd(year_, month_, day_, hour_, minute_, second_));
    }

    // Commented out old operators
    /* Previous implementations of arithmetic operators */

    /** Calculate difference between two Julian dates */
    Julian operator - (Julian const& lhs, Julian const& rhs) {
        jd_t jd_lhs = julian_to_jd(lhs.year(), lhs.month(), lhs.day(), lhs.hour(), lhs.minute(), lhs.second());
        jd_t jd_rhs = julian_to_jd(rhs.year(), rhs.month(), rhs.day(), rhs.hour(), rhs.minute(), rhs.second());
        return jd_lhs - jd_rhs;
    }

    /** Add months to Julian date
     * Handles month overflow and year transitions */
    Julian operator + (Julian const& jul, months const& month) {
        year_t y = jul.year() + month.count / 12;
        month_t m = jul.month() + month.count % 12;

        // Adjust for month overflow
        long long adjust = (m - 1) / 12 + (m - 12) / 12;
        y += adjust;
        m -= static_cast<month_t>(adjust * 12);

        // Ensure valid day for new month
        day_t d = std::min(jul.day(), gregorian_days_in_month(m, is_julian_leapyear(y)));
        return Julian(y, m, d, jul.hour(), jul.minute(), jul.second());
    }

    /** Subtract months from Julian date
     * Handles month underflow and year transitions */
    Julian operator - (Julian const& jul, months const& months) {
        year_t y = jul.year() - months.count / 12;
        month_t m = jul.month() - months.count % 12;

        // Adjust for month underflow
        int adjust = (m - 1) / 12 - (m - 12) / 12;
        y -= adjust;
        m += adjust * 12;

        day_t d = std::min(jul.day(), gregorian_days_in_month(m, is_julian_leapyear(y)));
        return Julian(y, m, d, jul.hour(), jul.minute(), jul.second());
    }

    /** Add years to Julian date
     * Handles leap year transitions */
    Julian operator + (Julian const& jul, years const& years) {
        year_t y = static_cast<year_t>(jul.year() + years.count);
        month_t m = jul.month();
        day_t d = std::min(jul.day(), gregorian_days_in_month(m, is_julian_leapyear(y)));
        return Julian(y, m, d, jul.hour(), jul.minute(), jul.second());
    }

    /** Subtract years from Julian date
     * Handles leap year transitions */
    Julian operator - (Julian const& jul, years const& years) {
        year_t y = static_cast<year_t>(jul.year() - years.count);
        month_t m = jul.month();
        day_t d = std::min(jul.day(), gregorian_days_in_month(m, is_julian_leapyear(y)));
        return Julian(y, m, d, jul.hour(), jul.minute(), jul.second());
    }

    // Commented out comparison operators
    /* Previous implementations of comparison operators */

    /** Accessor functions */
    year_t year(const Julian j) { return j.year(); }
    month_t month(const Julian j) { return j.month(); }
    day_t day(const Julian j) { return j.day(); }
    hour_t hour(const Julian j) { return j.hour(); }
    minute_t minute(const Julian j) { return j.minute(); }
    second_t second(const Julian j) { return j.second(); }
}