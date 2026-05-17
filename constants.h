#ifndef _constants_h_
#define _constants_h_

#include <cmath>

static const double_t PI = 3.1415926;
static const double_t C = 2.99792458E8;                 // speed of light in m/sec
static const double_t G = 6.67430E-11;                   // universal constant of gravitation, N kg^{-2} m^2
static const double_t MU = 1.32712E11;                   // gravitational parameter for sun, 1.32712E11 km^3/s^2
static const double_t DEG2RAD = PI / 180.0;             // convert degrees into radians
static const double_t RAD2DEG = 180.0f / PI;             // convert radians into degrees
static const double_t sqrt2 = 1.4142136;
static const double_t sqrt3 = 1.7320508;
static const double_t sin30 = 0.5;
static const double_t cos30 = sqrt3 / 2;
static const double_t sin60 = sqrt3 / 2;
static const double_t cos60 = 0.5f;

// physical constants related to sol ....
static const double_t DSOL = 1408.00;                   // density of sun = 1408 kg/m^
static const double_t RSOL = 695700.0;                   // radius of sun = 695700 km
static const double_t MSOL = 1988500E24;                // mass of sun =  1.9885000 E30 kg


// physical constants related to earth ...
static const double_t DANGVEL = -1.3E-15;                  // change in earths angular velocity, radians/sec year
static const double_t DEARTH = 5513.0;                   // density of earth = 5513 kg/m^3
static const double_t REARTH = 6378.137;                 // radius of earth = 6378.137 km
static const double_t MEARTH = 5.9722E24;                // mass of earth = 5.9722E24 kg
static const double_t EGRAV = 980.7;                     // gravity as earth surface in cm per s^2
static const double_t EEXOTEMP = 1273.0;
static const double_t MSOL_IN_EMASS = MSOL / MEARTH;         // suns mass expresses in terms of earth mass
static const double_t SIDD2SECS = 86164.0905;               // 1 sidereal day = 86164.0906 seconds
static const double_t SIDY2DAYS = 365.256363;               // 1 sidereal year = 365.256363 days
static const double_t SIDY2SECS = SIDY2DAYS * SIDD2SECS;     // 1 sidereal year = 31,471,982.3172 seconds
static const double_t SEC2HOUR = 3600.0;                   // 1 hour = 60 min * 60 sec/min = 3600 seconds per hour 
static const double_t earthTilt = 23.4;                     // earths axial tilt, in degrees
static const double_t EARTH_ALBEDO = 0.30;                  // earths albedo.
static const double_t EARTH_CONVECTION_FACTOR = 0.43;		    // from Hart, eq.20			 
static const double_t EARTH_WATER_MASS_PER_AREA = 3.83E15;   // grams per square kilo 
static const double_t CLOUD_COVERAGE_FACTOR = 1.839E-8;      // Km^2/kg
static const double_t EARTH_EFFECTIVE_TEMP = 250.0;         // effective temperature, degrees Kelvin
static const double_t FREEZING_POINT_OF_WATER = 273.15;	    // Units of degrees Kelvin	 
static const double_t EARTH_AVERAGE_CELSIUS = 14.0;			    // Average Earth Temperature  
static const double_t EARTH_AVERAGE_KELVIN = EARTH_AVERAGE_CELSIUS + FREEZING_POINT_OF_WATER;
static const double_t EARTH_SURF_PRES = 1013.25;             // atmospheric pressure at surface = 1013.25 millibars
static const double_t EARTH_SURF_PRES_IN_MMHG = 760.0;		  // Dole p. 15				*/
static const double_t EARTH_SURF_PRES_IN_PSI = 14.696;		  // Pounds per square inch	*/
static const double_t GAS_RETENTION_THRESHOLD = 6.0;			    // ratio of esc vel to RMS vel */

static const double_t ASTEROID_MASS_LIMIT = 0.001;          // in units of earth masses

// constants for astronomical distance and conversions.
static const double_t AU2KM = 149597871.;                // 1 AU = 149,597,870     km
static const double_t AU2M = 1000 * AU2KM;               // 1 AU = 149,597,870,000 m
static const double_t AU2LY = 1.5813e-5;                // 1 AU = 0.000015813     ly
static const double_t M2AU = 6.68458712E-12;            // 1 m = 6.68458712e-12   AU
static const double_t PC2LY = 3.26156;                  // 1 pc = 3.26156 ly
static const double_t CM2KM = 100000;                    // cm in a km
static const double_t MB2BAR = 1000.0;                  // 1000 millibar to a bar
static const double_t KM2M = 1000.0;                    // 1 km = 1000 m
#endif
