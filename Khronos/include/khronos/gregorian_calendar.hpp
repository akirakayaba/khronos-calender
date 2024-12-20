#pragma once
/**
(c) Garth Santor
Created: 2015-09-22
Last Updated: 2015-09-22
Khronos library 'Gregorian calendar' declarations.
*/

// Include required header files
#include <khronos/def.hpp>          // Core definitions
#include <khronos/calendar.hpp>      // Base calendar functionality
#include <khronos/julian_day.hpp>    // Julian Day calculations
#include <string>

namespace khronos {
    // User-defined literals for year conversions
    /* UDL - converts a Gregorian year CE to an astronomical Gregoran year.
     * Example: 2024_CE represents year 2024 CE */
    int operator"" _CE(unsigned long long);

    /* UDL - converts a Gregorian year BCE to an astronomical Gregorian year.
     * Example: 44_BCE represents 44 years Before Common Era */
    int operator"" _BCE(unsigned long long);

    // Calendar Operations
    /**	Leap year test for Proleptic Gregorian Calendar.
        @return 'true' if leap year, 'false' if not.
        @param year [in] Astronomical Gregorian year (1 CE = 1, 1 BCE = 0, 2 BCE = -1, etc.)
        @note Gregorian leap year occurs when year is divisible by 4, except century years
        must be divisible by 400 */
    bool is_gregorian_leapyear(int);

    /** Returns the number of days in a given month of the Gregorian Calendar.
     * @param month The month number (1-12)
     * @param isLeapYear Whether the year is a leap year
     * @return Number of days in the specified month */
    constexpr day_t gregorian_days_in_month(month_t month, bool isLeapYear) {
        return civil::days_in_month(month, isLeapYear);
    }

    /** Returns the full name of the given month in the Gregorian calendar.
     * @param month The month number (1-12)
     * @return String containing full month name (e.g., "January") */
    constexpr char const* gregorian_month_name(month_t month) {
        return civil::month_name_long(month);
    }

    /** Returns the abbreviated name of the given month in the Gregorian calendar.
     * @param month The month number (1-12)
     * @return String containing abbreviated month name (e.g., "Jan") */
    constexpr char const* gregorian_short_month_name(month_t month) {
        return civil::month_name_short(month);
    }

    /**	Proleptic Gregorian Calendar Date class.
     * Represents a complete date and time in the Gregorian calendar system
     * Supports dates both BCE and CE with time components */
    class Gregorian {
        // Private member variables representing date and time components
        year_t year_{ 1 };        // Default to year 1 CE
        month_t month_{ 1 };      // Default to January
        day_t day_{ 1 };          // Default to 1st of month
        hour_t hour_{ 0 };        // Default to midnight
        minute_t minute_{ 0 };    // Default to 0 minutes
        second_t second_{ 0 };    // Default to 0 seconds

    public:
        // CONSTRUCTORS
        /**
         * @brief Default constructor that will set current date/time if specified
         * @param isCurrTime now_t enum (WTIMEOFDAY or NOTIMEOFDAY)
         */
        Gregorian(now_t isCurrTime = WTIMEOFDAY) : Gregorian(Jd(isCurrTime)) {}

        /**
         * @brief Constructor that builds a Gregorian Date from a Julian Day number
         * @param jd Julian Day number to convert from
         */
        Gregorian(jd_t jd);

        /**
         * @brief Constructor that builds a Gregorian Date from a Julian Date object
         * @param jd_o The Julian date object to convert from
         */
        Gregorian(Jd const& jd_o) : Gregorian(jd_o.jd()) {}

        /**
         * @brief Constructor for date only (no time components)
         * @param year Year of the Gregorian date
         * @param month Month (1-12)
         * @param day Day of month
         */
        Gregorian(year_t year, month_t month, day_t day) :year_(year), month_(month), day_(day) {}

        /**
         * @brief Constructor that creates a Gregorian object including time of day
         * @param year Year of the Gregorian date
         * @param month Month (1-12)
         * @param day Day of month
         * @param hour Hours (0-23)
         * @param minute Minutes (0-59)
         * @param second Seconds (0-59)
         */
        Gregorian(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second)
            : year_(year), month_(month), day_(day), hour_(hour), minute_(minute), second_(second) {}

        // Accessor methods - return individual components of the date/time
        constexpr year_t year() const { return year_; }
        constexpr month_t month() const { return month_; }
        constexpr day_t day() const { return day_; }
        constexpr hour_t hour() const { return hour_; }
        constexpr minute_t minute() const { return minute_; }
        constexpr second_t second() const { return second_; }

        // Conversion operators
        /** Convert to Julian Day */
        operator Jd() const;
        /*operator Julian() const;*/ // Commented out conversion to Julian calendar

        /** Convert date to string representation */
        std::string to_string() const;
    };

    // Arithmetic operators for date calculations
    /** Add weeks to a Gregorian date */
    Gregorian operator+(const Gregorian& g, const weeks& daysToAdd);
    /** Subtract weeks from a Gregorian date */
    Gregorian operator-(const Gregorian& g, const weeks& daysToSubtract);
    /** Add days to a Gregorian date */
    Gregorian operator+(const Gregorian& g, const days& daysToAdd);
    /** Subtract days from a Gregorian date */
    Gregorian operator-(const Gregorian& g, const days& daysToSubtract);
    /** Calculate difference between two Gregorian dates */
    int operator-(const Gregorian&, const Gregorian&);

    // Conversion functions between Gregorian and Julian Day
    /** Convert Gregorian date to Julian Day number */
    jd_t gregorian_to_jd(const Gregorian& g);
    /** Convert Gregorian date components to Julian Day number */
    jd_t gregorian_to_jd(year_t, month_t, day_t);
    /** Convert Gregorian date and time components to Julian Day number */
    jd_t gregorian_to_jd(year_t, month_t, day_t, hour_t, minute_t, second_t);
    /** Convert Julian Day number to Gregorian date components */
    void jd_to_gregorian(jd_t, year_t&, month_t&, day_t&);
    /** Convert Julian Day number to Gregorian date and time components */
    void jd_to_gregorian(jd_t, year_t&, month_t&, day_t&, hour_t&, minute_t&, second_t&);

    /** Get day of week for a Gregorian date */
    civil_weekday_codes_long day_of_week(const Gregorian& g);

    // Month and year arithmetic operators
    /** Add months to a Gregorian date */
    Gregorian operator + (Gregorian const& lhs, months const& rhs);
    /** Subtract months from a Gregorian date */
    Gregorian operator - (Gregorian const& lhs, months const& rhs);
    /** Add years to a Gregorian date */
    Gregorian operator + (Gregorian const& lhs, years const& rhs);
    /** Subtract years from a Gregorian date */
    Gregorian operator - (Gregorian const& lhs, years const& rhs);

    /** Stream output operator for Gregorian dates */
    std::ostream& operator<<(std::ostream& os, const Gregorian& date);

    // Element accessor functions
    /** Get year component of Gregorian date */
    year_t year(const Gregorian& g);
    /** Get month component of Gregorian date */
    month_t month(const Gregorian& g);
    /** Get day component of Gregorian date */
    day_t day(const Gregorian& g);
    /** Get hour component of Gregorian date */
    hour_t hour(const Gregorian& g);
    /** Get minute component of Gregorian date */
    minute_t minute(const Gregorian& g);
    /** Get second component of Gregorian date */
    second_t second(const Gregorian& g);

} // end-of-namespace khronos