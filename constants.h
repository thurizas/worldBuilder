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
static const float DANGVEL = -1.3E-15;                  // change in earths angular velocity, radians/sec year
static const float DEARTH = 5513.0f;                   // density of earth = 5513 kg/m^3
static const float REARTH = 6378.137f;                 // radius of earth = 6378.137 km
static const float MEARTH = 5.9722E24f;                // mass of earth = 5.9722E24 kg
static const float EGRAV = 980.7;                     // gravity as earth surface in cm per s^2
static const float EEXOTEMP = 1273.0f;
static const float MSOL_IN_EMASS = MSOL / MEARTH;         // suns mass expresses in terms of earth mass
static const float SIDD2SECS = 86164.0905f;               // 1 sidereal day = 86164.0906 seconds
static const float SIDY2DAYS = 365.256363f;               // 1 sidereal year = 365.256363 days
static const float SIDY2SECS = SIDY2DAYS * SIDD2SECS;     // 1 sidereal year = 31,471,982.3172 seconds
static const float SEC2HOUR = 3600.0f;                   // 1 hour = 60 min * 60 sec/min = 3600 seconds per hour 
static const float earthTilt = 23.4f;                     // earths axial tilt, in degrees
static const float EARTH_ALBEDO = 0.30f;                  // earths albedo.
static const float EARTH_CONVECTION_FACTOR = 0.43f;		    // from Hart, eq.20			 
static const float EARTH_WATER_MASS_PER_AREA = 3.83E15;   // grams per square kilo 
static const float CLOUD_COVERAGE_FACTOR = 1.839E-8;      // Km^2/kg
static const float EARTH_EFFECTIVE_TEMP = 250.0f;         // effective temperature, degrees Kelvin
static const float FREEZING_POINT_OF_WATER = 273.15f;	    // Units of degrees Kelvin	 
static const float EARTH_AVERAGE_CELSIUS = 14.0f;			    // Average Earth Temperature  
static const float EARTH_AVERAGE_KELVIN = EARTH_AVERAGE_CELSIUS + FREEZING_POINT_OF_WATER;
static const float EARTH_SURF_PRES = 1013.25;             // atmospheric pressure at surface = 1013.25 millibars
static const float EARTH_SURF_PRES_IN_MMHG = 760.0f;		  // Dole p. 15				*/
static const float EARTH_SURF_PRES_IN_PSI = 14.696f;		  // Pounds per square inch	*/
static const float GAS_RETENTION_THRESHOLD = 6.0;			    // ratio of esc vel to RMS vel */

static const float ASTEROID_MASS_LIMIT = 0.001f;          // in units of earth masses

// constants for astronomical distance and conversions.
static const float AU2KM = 149597871.;                // 1 AU = 149,597,870     km
static const float AU2M = 1000 * AU2KM;               // 1 AU = 149,597,870,000 m
static const float AU2LY = 1.5813e-5f;                // 1 AU = 0.000015813     ly
static const float M2AU = 6.68458712E-12f;            // 1 m = 6.68458712e-12   AU
static const float PC2LY = 3.26156f;                  // 1 pc = 3.26156 ly
static const float CM2KM = 100000;                    // cm in a km
static const float MB2BAR = 1000.0f;                  // 1000 millibar to a bar
static const float KM2M = 1000.0f;                    // 1 km = 1000 m
#endif
