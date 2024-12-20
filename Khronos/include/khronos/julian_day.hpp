#pragma once
/*	julian_day.hpp

	Khronos library Julian Day class declaration.

=============================================================
Revision History
-------------------------------------------------------------

Version 2021.09.25
	Repaced relational operators with <=>

Version 2016.09.30
	Added: Phase List

Version 2015.09.21
	Initial Release


=============================================================

Copyright Garth Santor/Trinh Han

The copyright to the computer program(s) herein
is the property of Garth Santor/Trinh Han, Canada.
The program(s) may be used and/or copied only with
the written permission of Garth Santor/Trinh Han
or in accordance with the terms and conditions
stipulated in the agreement/contract under which
the program(s) have been supplied.
=============================================================*/

#include <cmath>
#include <string>
#include <format>
#include <ostream>
#include <khronos/def.hpp>
#include <khronos/calendar.hpp>
#include <khronos/timeofday.hpp>
#include <khronos/utility.hpp>

namespace khronos {
    /** Convert Julian Day to Julian Day Number by removing time component */
    jd_t jd_to_jdn(jd_t);

    /** Julian Day class
     * Represents a date/time as a continuous count of days since noon,
     * January 1, 4713 BCE (on the Julian calendar) */
    class Jd {
    private:
        jd_t jd_value;  // Julian date value (can be int or double based on precision needed)

    public:
        /** Default constructor - initializes to current date/time */
        Jd();

        /** Constructor with specific Julian Day value
         * @param jd Julian Day Number with optional fractional part for time */
        Jd(jd_t jd);

        /** Constructor with time flag
         * @param flag WTIMEOFDAY or NOTIMEOFDAY to include/exclude current time */
        Jd(now_t flag);

        /** Subtract two Julian Days to get number of days between them */
        double operator-(Jd& other);

        /** Get the Julian Day value */
        constexpr jd_t jd() const { return jd_value; }

        /** Comparison operators */
        //friend auto operator <=> (Jd const& lhs, Jd const& rhs) { return lhs.jd() <=> rhs.jd(); }

        /** Compare Julian Day with raw JD value */
        bool operator==(jd_t rhs) const {
            return jd_value == rhs;
        }

        /* Compare two Julian Day objects */
        /*bool operator==(const Jd& rhs) const {
            return jd_value == rhs.jd_value;
        }*/

        /** Arithmetic operators for days */
        /** Add days to Julian Day */
        friend Jd operator+(Jd const& lhs, days const& rhs) {
            return Jd(lhs.jd_value + rhs.count);
        }
        /** Subtract days from Julian Day */
        friend Jd operator-(Jd const& lhs, days const& rhs) {
            return Jd(lhs.jd_value - rhs.count);
        }

        /** Arithmetic operators for weeks */
        /** Add weeks to Julian Day */
        friend Jd operator + (Jd const& lhs, weeks const& rhs) {
            return Jd(lhs.jd() + rhs.count * DAYS_IN_WEEK);
        }
        /** Subtract weeks from Julian Day */
        friend Jd operator - (Jd const& lhs, weeks const& rhs) {
            return Jd(lhs.jd() - rhs.count * DAYS_IN_WEEK);
        }

        /** Arithmetic operators for years */
        /** Add years to Julian Day (using mean tropical year) */
        friend Jd operator + (Jd const& lhs, years const& rhs) {
            return Jd(lhs.jd() + rhs.count * EARTH_ORBITAL_PERIOD_DAYS);
        }
        /** Subtract years from Julian Day (using mean tropical year) */
        friend Jd operator - (Jd const& lhs, years const& rhs) {
            return Jd(lhs.jd() - rhs.count * EARTH_ORBITAL_PERIOD_DAYS);
        }

        /** Stream output operations */
        /** Output Julian Day to stream */
        friend std::ostream& operator<<(std::ostream& os, const Jd& jd);
        /** Convert Julian Day to string representation */
        std::string to_string() const;
    };

    /** Additional comparison operators outside class definition */
    //jd_t operator - (Jd const& lhs, Jd const& rhs) { return lhs.jd() - rhs.jd(); }

    /** Three-way comparison operator for Julian Days */
    constexpr auto operator <=> (Jd const& lhs, Jd const& rhs) { return lhs.jd() <=> rhs.jd(); }
    /** Equality comparison operator for Julian Days */
    constexpr auto operator == (Jd const& lhs, Jd const& rhs) { return lhs.jd() == rhs.jd(); }

    /** Calculate day of week from Julian Day
     * @param jd Julian Day Number
     * @return Day of week (0=Sunday, 1=Monday, etc.) */
    civil_weekday_codes_long day_of_week(const jd_t& jd);

} // end-of-namespace khronos