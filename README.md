# Khronos Calendar Conversion Library

## Overview
Khronos is a comprehensive C++ library for calendar date conversions and calculations. It provides robust support for multiple calendar systems and precise date/time conversions between them.

## Supported Calendar Systems
- Gregorian Calendar (Current civil calendar)
- Julian Calendar (Historical)
- Islamic Calendar (Hijri)
- Hebrew Calendar
- Vulcan Calendar (Star Trek)

## Features
- Convert dates between any supported calendar systems
- Perform date arithmetic (add/subtract days, months, years)
- Calculate day of week
- Handle leap years
- Support for time components (hours, minutes, seconds)
- Uses Julian Day Number (JDN) as an intermediate representation
- Astronomically accurate calculations

## Key Components

### Core Classes
- `Jd`: Julian Day representation
- `Gregorian`: Gregorian calendar date
- `Julian`: Julian calendar date
- `Islamic`: Islamic calendar date
- `Hebrew`: Hebrew calendar date
- `Vulcan`: Vulcan calendar date

### Date Handling Features
- Date component extraction (year, month, day)
- Time component handling (hour, minute, second)
- Calendar-specific leap year calculations
- Month length determinations
- Day of week calculations

### Time Conversion Features
- Support for different time epochs
- Handling of calendar-specific time starts (noon/midnight)
- Time zone independent calculations

## Installation

### Requirements
- C++17 or later
- Standard C++ compiler (GCC, Clang, MSVC)

### Build Process
1. Clone the repository
```bash
git clone [repository-url]
```

2. Create a build directory
```bash
mkdir build
cd build
```

3. Run CMake
```bash
cmake ..
```

4. Build the project
```bash
cmake --build .
```

## Usage Examples

### Basic Date Conversion
```cpp
// Convert Gregorian to Julian date
Gregorian g(2024, 1, 1);
Julian j = g;

// Convert Islamic to Hebrew date
Islamic i(1445, 6, 15);
Hebrew h = i;
```

### Date Arithmetic
```cpp
// Add days to a date
Gregorian date(2024, 1, 1);
date = date + days(10);

// Add months
date = date + months(2);

// Add years
date = date + years(1);
```

### Getting Date Information
```cpp
// Check if year is leap year
bool isLeap = is_gregorian_leapyear(2024);

// Get day of week
civil_weekday_codes_long dow = day_of_week(date);

// Get month name
const char* monthName = gregorian_month_name(1);
```

## Technical Details

### Julian Day Number
- Used as intermediate representation for all conversions
- Continuous count of days since noon on January 1, 4713 BCE (Julian)
- Provides uniform reference for all calendar systems

### Precision
- Handles dates from 4713 BCE to far future
- Sub-second precision for time components
- Accurate leap year calculations for all calendar systems

### Calendar-Specific Features
- Gregorian: Modern civil calendar with 400-year leap cycle
- Julian: Historical calendar with simple 4-year leap cycle
- Islamic: Lunar calendar with 30-year cycle
- Hebrew: Lunisolar calendar with 19-year cycle
- Vulcan: Star Trek calendar with specific epoch and conversion rules

## Contributing
Contributions are welcome! Please follow these steps:
1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Submit a pull request

## License
This library is distributed under the terms of the MIT license.

## References
- Meeus, Jean (1998) "Astronomical Algorithms" (2nd ed.) Willmann-Bell, Inc.
- GATS Companion to Calendars

## Acknowledgments
Originally created by Garth Santor with contributions from Trinh Han.

## Version History
- v1.3.0 (2021-10-19): Added Vulcan calendar
- v1.2.0 (2020-10-04): Published as GATS Companion
- v1.1.0 (2019-10-10): Added Islamic calendar improvements
- v1.0.0 (2013-10-18): Initial release
