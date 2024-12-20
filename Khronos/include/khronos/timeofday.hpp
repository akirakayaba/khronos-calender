#pragma once

/*
khronos\timeofday.hpp
(c) Garth Santor
Created: 2015-09-22
Last Updated: 2015-09-22

Khronos library 'time-of-day' declarations.
*/


#include <khronos/def.hpp>


namespace khronos {
	// LITERALS
	/* UDL - converts an 'AM' hour to 'military' hour. */
	int operator"" _am(unsigned long long);
	/* UDL - converts an 'PM' hour to 'military' hour. */
	int operator"" _pm(unsigned long long);
	/* Seconds per day. */
	constexpr unsigned SECONDS_PER_DAY = 24 * 60 * 60;


	/* H:M:S.S to time-of-day [0.0..1.0) */
	 double tod(int, int, double);

	/**	Convert Time-of-day (TOD) to hours, minutes, seconds.  Civil days run from midnight to midnight.
		@param tod [in] a time-of-day [0..1)
		@param hours [out] 0-23
		@param minutes [out] 0-59
		@param seconds [out] [0.0..60.0)
		*/
	 void tod_to_hms(const tod_t tod, hour_t& hours, minute_t& minutes, second_t& seconds);
} // end-of-namespace khronos
