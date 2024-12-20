/**	@file	gregorian.cpp
    @author	Garth Santor
    @date	2013-09-19

    Gregorian calendar class implementation.
    */

#include <khronos/gregorian_calendar.hpp>
#include <khronos/julian_day.hpp>
#include <khronos/julian_calendar.hpp>
#include <String>
#include <sstream>
#include <iomanip>
#include <stdexcept>

namespace khronos
{
    // User-defined literals for time conversion
    /** Convert 12-hour AM time to 24-hour format
     * Example: 10_am -> 10, 12_am -> 0 */
    int operator"" _am(unsigned long long hour) {
        if (hour >= 1 && hour <= 12) return static_cast<int>((hour == 12) ? 0 : hour);
        else return 0;
    }

    /** Convert 12-hour PM time to 24-hour format
     * Example: 2_pm -> 14, 12_pm -> 12 */
    int operator"" _pm(unsigned long long hour) {
        if (hour >= 1 && hour <= 12) return static_cast<int>((hour == 12) ? 12 : hour + 12);
        else return 0;
    }

    /** Convert Common Era year to astronomical year
     * Example: 2024_CE -> 2024 */
    int operator"" _CE(unsigned long long year) {
        return static_cast<int>(year);
    }

    /** Convert Before Common Era year to astronomical year
     * Example: 44_BCE -> -43 (astronomical year) */
    int operator"" _BCE(unsigned long long year) {
        return -static_cast<int>(year) + 1;;
    }

    /** Determine if a given year is a leap year in the Gregorian calendar
     * @param year Astronomical year number
     * @return true if leap year, false otherwise
     * A year is a leap year if:
     * - It's divisible by 400, OR
     * - It's divisible by 4 but not by 100 */
    bool is_gregorian_leapyear(int year) {
        return (year % 400 == 0) || ((year % 4 == 0) && (year % 100 != 0));
    }

    /** Calculate day of week for a Gregorian date
     * @param g Gregorian date
     * @return Day of week code (0=Sunday, 1=Monday, etc.) */
    civil_weekday_codes_long day_of_week(const Gregorian& g) {
        jd_t jd = gregorian_to_jd(g);
        return day_of_week(jd);
    }

    /** Constructor to create Gregorian date from Julian Day number */
    Gregorian::Gregorian(jd_t jd) {
        jd_to_gregorian(jd, year_, month_, day_, hour_, minute_, second_);
    }

    /** Convert Gregorian date to string representation
     * Format: "DayOfWeek, Month Day Year CE/BCE, HH:MM:SS am/pm" */
    std::string Gregorian::to_string() const {
        using namespace civil;
        std::stringstream ss;

        ss << day_name(day_of_week(*this)) << ", ";
        ss << gregorian_month_name(month_) << " ";
        ss << day_ << " ";

        // Determine the Common Era notation
        std::string commonEraNotation = (year_ > 0) ? "CE" : "BCE";
        year_t adjustedYear = (year_ > 0) ? year_ : -year_ + 1;

        ss << adjustedYear << " " << commonEraNotation << ", ";

        // Format time in 12-hour format with leading zeros for minutes and seconds
        hour_t formattedHour = (hour_ % 12);
        formattedHour = (formattedHour == 0) ? 12 : formattedHour;
        ss << formattedHour << ":";
        ss << std::setfill('0') << std::setw(2) << minute_ << ":";
        ss << std::setfill('0') << std::setw(2) << second_ << " ";

        std::string meridiem = (hour_ < 12) ? "am" : "pm";
        ss << meridiem;

        return ss.str();
    }

    /** Stream output operator for Gregorian dates */
    std::ostream& operator<<(std::ostream& os, const Gregorian& gregorian) {
        return os << gregorian.to_string();
    }

    /** Add months to a Gregorian date
     * Handles month overflow and adjusts days for different month lengths */
    Gregorian operator+(const Gregorian& lhs, const months& rhs) {
        year_t year = lhs.year() + rhs.count / 12;
        month_t month = lhs.month() + rhs.count % 12;
        int adjust = (month - 1) / 12 + (month - 12) / 12;
        year += adjust;
        month -= adjust * 12;
        day_t day = static_cast<int>(std::min(lhs.day(), gregorian_days_in_month(month, is_gregorian_leapyear(year))));

        return Gregorian(year, month, day, lhs.hour(), lhs.minute(), lhs.second());
    }

    /** Subtract months from a Gregorian date
     * Handles month underflow and adjusts days for different month lengths */
    Gregorian operator-(const Gregorian& lhs, const months& rhs) {
        year_t year = lhs.year() - rhs.count / 12;
        month_t month = lhs.month() - rhs.count % 12;
        int adjust = (month - 1) / 12 - (month - 12) / 12;
        year -= adjust;
        month += adjust * 12;
        day_t day = static_cast<int>(std::min(lhs.day(), gregorian_days_in_month(month, is_gregorian_leapyear(year))));

        return Gregorian(year, month, day, lhs.hour(), lhs.minute(), lhs.second());
    }

    /** Add years to a Gregorian date
     * Handles special case for Feb 29 in leap years */
    Gregorian operator+(const Gregorian& lhs, const years& rhs) {
        year_t year = static_cast<year_t>(lhs.year() + rhs.count);
        month_t month = lhs.month();
        day_t day = static_cast<int>((month == 2 && lhs.day() == 29 && !is_gregorian_leapyear(year)) ? 28 : lhs.day());

        return Gregorian(year, month, day, lhs.hour(), lhs.minute(), lhs.second());
    }

    /** Subtract years from a Gregorian date
     * Handles special case for Feb 29 in leap years */
    Gregorian operator-(const Gregorian& lhs, const years& rhs) {
        year_t year = static_cast<year_t>(lhs.year() - rhs.count);
        month_t month = lhs.month();
        day_t day = static_cast<int>((month == 2 && lhs.day() == 28 && !is_gregorian_leapyear(year)) ? 28 : lhs.day());

        return Gregorian(year, month, day, lhs.hour(), lhs.minute(), lhs.second());
    }

    /** Convert Gregorian date to Julian Day number */
    Gregorian::operator Jd() const {
        return Jd(gregorian_to_jd(year_, month_, day_, hour_, minute_, second_));
    }

    /** Calculate the number of days between two Gregorian dates */
    int operator-(const Gregorian& a, const Gregorian& b) {
        Jd i = Jd(gregorian_to_jd(a));
        Jd k = Jd(gregorian_to_jd(b));
        return i.jd() - k.jd();
    }

    /** Add days to a Gregorian date */
    Gregorian operator+(const Gregorian& g, const days& daysToAdd) {
        jd_t jd = gregorian_to_jd(g);  // Convert Gregorian to Julian date
        jd += daysToAdd.count;  // Access the count field from the struct and add
        return Gregorian(jd);
    }

    /** Subtract days from a Gregorian date */
    Gregorian operator-(const Gregorian& g, const days& daysToSubtract) {
        jd_t jd = gregorian_to_jd(g);  // Convert Gregorian to Julian date
        jd -= daysToSubtract.count;  // Access the count field from the struct and subtract
        return Gregorian(jd);
    }

    /** Add weeks to a Gregorian date */
    Gregorian operator+(const Gregorian& g, const weeks& weeksToAdd) {
        jd_t jd = gregorian_to_jd(g);
        jd += weeksToAdd.count * 7;  // Convert weeks to days
        return Gregorian(jd);
    }

    /** Subtract weeks from a Gregorian date */
    Gregorian operator-(const Gregorian& g, const weeks& weeksToSubtract) {
        jd_t jd = gregorian_to_jd(g);
        jd -= weeksToSubtract.count * 7;  // Convert weeks to days
        return Gregorian(jd);
    }

    // Accessor function implementations
    /** Get year component of Gregorian date */
    year_t year(const Gregorian& g) { return g.year(); }
    /** Get month component of Gregorian date */
    month_t month(const Gregorian& g) { return g.month(); }
    /** Get day component of Gregorian date */
    day_t day(const Gregorian& g) { return g.day(); }
    /** Get hour component of Gregorian date */
    hour_t hour(const Gregorian& g) { return g.hour(); }
    /** Get minute component of Gregorian date */
    minute_t minute(const Gregorian& g) { return g.minute(); }
    /** Get second component of Gregorian date */
    second_t second(const Gregorian& g) { return g.second(); }
}