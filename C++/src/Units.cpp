/*
 * Units.cpp
 *
 * Contact: Jeff Maddalon
 * NASA LaRC
 *
 * Conversion to internal units: meters, kilogrames, seconds, radians, ...
 *
 * Copyright (c) 2011-2017 United States Government as represented by
 * the National Aeronautics and Space Administration.  No copyright
 * is claimed in the United States under Title 17, U.S.Code. All Other
 * Rights Reserved.
 */

#include "Units.h"
#include "Util.h"
#include "Constants.h"
#include "format.h"
#include "string_util.h"
//#include "DebugSupport.h"
#if defined(_MSC_VER)
#include <regex>
#else
#include <regex.h>
#endif
#include <cstdio>
#include <sstream>
#include <map>
#include <string.h>



using namespace larcfm;
using namespace std;

// The functions below use the "construct-on-first-read" pattern, which avoids
// the static initialization fiasco problem.  This problem manifests itself differently
// between g++ and Visual C++, so be careful if you want to "optimize" this section.

static double FormalATM_unspecified() {
	static double ans = 1.0;
	return ans;
}
static double FormalATM_unitless() {
	static double ans = 1.0;
	return ans;
}
static double FormalATM_internal() {
	static double ans = 1.0;
	return ans;
}

static double FormalATM_m() {
	static double ans = 1.0;
	return ans;
}
static double FormalATM_km() {
	static double ans = 1000.0 * FormalATM_m();
	return ans;
}
static double FormalATM_NM() {
	static double ans = 1852.0 * FormalATM_m();
	return ans;
}
static double FormalATM_ft() {
	static double ans = 0.3048 * FormalATM_m();
	return ans;
}
static double FormalATM_mile() {
	static double ans = 5280.0 * FormalATM_ft();
	return ans;
}
static double FormalATM_inch() {
	static double ans = FormalATM_ft() / 12.0;
	return ans;
}
static double FormalATM_yard() {
	static double ans = 3.0 * FormalATM_ft();
	return ans;
}
static double FormalATM_mm() {
	static double ans = 0.001 * FormalATM_m();
	return ans;
}

static double FormalATM_m2() {
	static double ans = FormalATM_m() * FormalATM_m();
	return ans;
}
static double FormalATM_ft2() {
	static double ans = FormalATM_ft() * FormalATM_ft();
	return ans;
}

static double FormalATM_kg() {
	static double ans = 1.0;
	return ans;
}
static double FormalATM_pound_mass() {
	static double ans = 0.45359237 * FormalATM_kg();
	return ans;
}

static double FormalATM_s() {
	static double ans = 1.0;
	return ans;
}
static double FormalATM_min() {
	static double ans = 60.0 * FormalATM_s();
	return ans;
}
static double FormalATM_hour() {
	static double ans = 3600.0 * FormalATM_s();
	return ans;
}
static double FormalATM_day() {
	static double ans = 86400.0 * FormalATM_s();
	return ans;
}
static double FormalATM_ms() {
	static double ans = 0.001 * FormalATM_s();
	return ans;
}

static double FormalATM_rad() {
	static double ans = 1.0;
	return ans;
}
static double FormalATM_deg() {
	static double ans = M_PI / 180.0;
	return ans;
}

static double FormalATM_radian_per_second() {
	static double ans = FormalATM_rad() / FormalATM_s();
	return ans;
}

static double FormalATM_degree_per_second() {
	static double ans = FormalATM_deg() / FormalATM_s();
	return ans;
}

static double FormalATM_mps() {
	static double ans = 1.0;
	return ans;
}
static double FormalATM_kph() {
	static double ans = FormalATM_km() / FormalATM_hour();
	return ans;
}
static double FormalATM_kn() {
	static double ans = FormalATM_NM() / FormalATM_hour();
	return ans;
}
static double FormalATM_fpm() {
	static double ans = FormalATM_ft() / FormalATM_min();
	return ans;
}
static double FormalATM_mph() {
	static double ans = FormalATM_mile() / FormalATM_hour();
	return ans;
}
static double FormalATM_foot_per_second() {
	static double ans = FormalATM_ft() / FormalATM_s();
	return ans;
}

static double FormalATM_meter_per_second2() {
	static double ans = FormalATM_m() / (FormalATM_s() * FormalATM_s());
	return ans;
}
double larcfm::FormalATM_gn() {
	static double ans = 9.80665 * FormalATM_meter_per_second2();
	return ans;
}
static double FormalATM_foot_per_second2() {
	static double ans = FormalATM_ft() / (FormalATM_s() * FormalATM_s());
	return ans;
}

static double FormalATM_newton() {
	static double ans = FormalATM_kg() * FormalATM_meter_per_second2();
	return ans;
}
static double FormalATM_slug() {
	static double ans = FormalATM_pound_mass() * FormalATM_gn()
							/ FormalATM_foot_per_second2();
	return ans;
}
static double FormalATM_pound_force() {
	static double ans = FormalATM_slug() * FormalATM_foot_per_second2();
	return ans;
}

static double FormalATM_joule() {
	static double ans = FormalATM_newton() * FormalATM_m();
	return ans;
}
static double FormalATM_foot_pound_force() {
	static double ans = FormalATM_ft() * FormalATM_pound_force();
	return ans;
}


static double FormalATM_pascal() {
	static double ans = FormalATM_newton() / (FormalATM_m() * FormalATM_m());
	return ans;
}
double larcfm::FormalATM_P0() {
	static double ans = 101325.0 * FormalATM_pascal();
	return ans;
}
static double FormalATM_atm() {
	static double ans = 1.0 * FormalATM_P0();
	return ans;
}

const double Units::unspecified = Units::getFactor("unspecified");
const double Units::unitless = Units::getFactor("unitless");
const double Units::internal = Units::getFactor("internal");

const double Units::m = Units::getFactor("m");
const double Units::km = Units::getFactor("km");
const double Units::nmi = Units::getFactor("NM");
const double Units::NM = Units::getFactor("NM");
const double Units::ft = Units::getFactor("ft");
const double Units::mm = Units::getFactor("mm");

const double Units::s = Units::getFactor("s");
const double Units::min = Units::getFactor("min");
const double Units::hour = Units::getFactor("hour");
const double Units::day = Units::getFactor("day");
const double Units::ms = Units::getFactor("ms");

const double Units::rad = Units::getFactor("rad");
const double Units::deg = Units::getFactor("deg");

const double Units::kg = Units::getFactor("kg");
const double Units::pound_mass = Units::getFactor("pound_mass");

const double Units::mps = Units::getFactor("mps");
const double Units::meter_per_second = Units::getFactor("meter_per_second");
const double Units::kph = Units::getFactor("kph");
const double Units::knot = Units::getFactor("knot");
const double Units::kn = Units::getFactor("kn");
const double Units::fpm = Units::getFactor("fpm");

const double Units::meter_per_second2 = Units::getFactor("meter_per_second2");
const double Units::gn = FormalATM_gn();
const double Units::G = Units::getFactor("G");

const double Units::newton = Units::getFactor("newton");
const double Units::pascal = Units::getFactor("pascal");

const double Units::P0 = FormalATM_P0();
const double Units::atm = Units::getFactor("atm");

namespace {

// The unit groups. Two units are compatible when they are in the same group.
enum UnitGroup {
	G_UNSPECIFIED, G_UNITLESS, G_INTERNAL,
	G_ANGLE, G_FREQUENCY, G_ANGULAR_SPEED, G_ANGULAR_ACCELERATION,
	G_TIME, G_LENGTH, G_MASS, G_TEMPERATURE, G_SPEED, G_ACCELERATION,
	G_AREA, G_VOLUME, G_FORCE, G_ENERGY, G_TORQUE, G_MOMENT_OF_INERTIA,
	G_CURRENT, G_POWER, G_VOLTAGE, G_CHARGE, G_RESISTANCE, G_CAPACITANCE,
	G_PRESSURE, G_DENSITY, G_DENSITY_RATE
};

struct UnitEntry {
	std::string canonical;
	double factor;
	UnitGroup group;
	UnitEntry() : canonical(), factor(0.0), group(G_UNSPECIFIED) {}
	UnitEntry(const std::string& c, double f, UnitGroup g) : canonical(c), factor(f), group(g) {}
};

typedef std::map<std::string, UnitEntry> UnitTable;

// The factors of degreeC and degreeF, as in the Java version. A conversion with
// these factors uses an offset (see Units::from and Units::to).
const double DEGREE_C = -1.0;
const double DEGREE_F = -2.0;
const double C_OFFSET = 273.15;
const double F_OFFSET = 273.15 * 1.8 - 32.0;
const double DEGREE_R = 1.0 / 1.8;

// Adds the names of one unit to the table. The names after the first are optional.
void add(UnitTable& t, const std::string& canonical, double factor, UnitGroup group,
		const char* n1, const char* n2 = 0, const char* n3 = 0, const char* n4 = 0,
		const char* n5 = 0, const char* n6 = 0) {
	const char* const names[] = { n1, n2, n3, n4, n5, n6 };
	for (size_t i = 0; i < sizeof(names) / sizeof(names[0]) && names[i] != 0; i++) {
		t[names[i]] = UnitEntry(canonical, factor, group);
	}
}

// The table of the unit names. It has the units of the Java version, with the same
// factors and the same groups, and the names that only the C++ version had before.
// Function-local static: see the note on the static initialization fiasco above.
const UnitTable& unitTable() {
	static UnitTable* table = 0;
	if (table == 0) {
		UnitTable& t = *(new UnitTable());
		const double ft = FormalATM_ft();
		const double inch = FormalATM_inch();
		const double mm = FormalATM_mm();
		const double slug = FormalATM_slug();
		const double lbf = FormalATM_pound_force();
		const double pa = FormalATM_pascal();
		const double ft2 = ft * ft;
		const double in2 = inch * inch;
		const double ft3 = ft * ft * ft;
		const double in3 = inch * inch * inch;
		const double mmHg = 133.3224 * pa;
		const double bar = 100000.0 * pa;

		add(t, "unspecified", FormalATM_unspecified(), G_UNSPECIFIED, "unspecified");
		add(t, "unitless", FormalATM_unitless(), G_UNITLESS, "unitless", "none");
		add(t, "internal", FormalATM_internal(), G_INTERNAL, "internal");

		add(t, "rad", FormalATM_rad(), G_ANGLE, "rad", "radian");
		add(t, "deg", FormalATM_deg(), G_ANGLE, "deg", "degree", "\xC2\xB0");
		add(t, "Hz", 1.0 / FormalATM_s(), G_FREQUENCY, "Hz", "hertz");
		add(t, "rad/s", FormalATM_radian_per_second(), G_ANGULAR_SPEED, "rad/s", "radian_per_second");
		add(t, "deg/s", FormalATM_degree_per_second(), G_ANGULAR_SPEED, "deg/s", "degree/s");
		add(t, "hertzAngular", 2 * M_PI * FormalATM_radian_per_second(), G_ANGULAR_SPEED, "hertzAngular");
		add(t, "rad/s^2", FormalATM_rad() / (FormalATM_s() * FormalATM_s()), G_ANGULAR_ACCELERATION, "rad/s^2", "radian/s^2");
		add(t, "deg/s^2", FormalATM_deg() / (FormalATM_s() * FormalATM_s()), G_ANGULAR_ACCELERATION, "deg/s^2", "degree/s^2");

		add(t, "s", FormalATM_s(), G_TIME, "s", "second");
		add(t, "ns", 1.0e-9 * FormalATM_s(), G_TIME, "ns");
		add(t, "min", FormalATM_min(), G_TIME, "min", "minute", "minutes");
		add(t, "hour", FormalATM_hour(), G_TIME, "hour", "h", "hr");
		add(t, "day", FormalATM_day(), G_TIME, "day", "d");
		add(t, "ms", FormalATM_ms(), G_TIME, "ms");

		add(t, "m", FormalATM_m(), G_LENGTH, "m", "meter", "metre");
		add(t, "mm", mm, G_LENGTH, "mm", "millimeter");
		add(t, "ft", ft, G_LENGTH, "ft", "feet", "foot");
		add(t, "km", FormalATM_km(), G_LENGTH, "km", "kilometer", "kilometre");
		add(t, "in", inch, G_LENGTH, "in", "inch");
		add(t, "yard", FormalATM_yard(), G_LENGTH, "yard");
		// "nm" is accepted as nautical miles (in SI, nm means nanometers)
		add(t, "NM", FormalATM_NM(), G_LENGTH, "NM", "nmi", "nm", "nautical_mile");
		add(t, "mi", FormalATM_mile(), G_LENGTH, "mi", "mile");

		add(t, "kg", FormalATM_kg(), G_MASS, "kg", "kilogram");
		add(t, "slug", slug, G_MASS, "slug");
		add(t, "lbm", FormalATM_pound_mass(), G_MASS, "lbm", "pound_mass");

		add(t, "K", 1.0, G_TEMPERATURE, "K", "degreeK");
		add(t, "degreeC", DEGREE_C, G_TEMPERATURE, "degreeC", "\xC2\xB0" "C");
		add(t, "degreeF", DEGREE_F, G_TEMPERATURE, "degreeF", "\xC2\xB0" "F");
		add(t, "degreeR", DEGREE_R, G_TEMPERATURE, "degreeR", "\xC2\xB0" "R");

		add(t, "m/s", FormalATM_mps(), G_SPEED, "m/s", "mps", "meter_per_second", "metre_per_second");
		add(t, "km/h", FormalATM_kph(), G_SPEED, "km/h", "kph", "kilometer_per_hour", "kilometre_per_hour");
		add(t, "ft/s", FormalATM_foot_per_second(), G_SPEED, "ft/s", "fps", "foot_per_second", "feet_per_second", "feet/second");
		add(t, "kn", FormalATM_kn(), G_SPEED, "kn", "knot", "kts");
		add(t, "mph", FormalATM_mph(), G_SPEED, "mph");
		add(t, "fpm", FormalATM_fpm(), G_SPEED, "fpm", "ft/min", "foot/min", "feet/min", "foot_per_minute", "feet_per_minute");

		add(t, "m/s^2", FormalATM_meter_per_second2(), G_ACCELERATION, "m/s^2", "meter_per_second2");
		add(t, "ft/s^2", FormalATM_foot_per_second2(), G_ACCELERATION, "ft/s^2", "foot_per_second2");
		add(t, "G", FormalATM_gn(), G_ACCELERATION, "G");

		add(t, "m^2", FormalATM_m2(), G_AREA, "m^2", "meter2", "metre2");
		add(t, "ft^2", FormalATM_ft2(), G_AREA, "ft^2", "foot2");
		add(t, "in^2", in2, G_AREA, "in^2", "inch2");

		add(t, "m^3", 1.0, G_VOLUME, "m^3", "meter3", "metre3");
		add(t, "ft^3", ft3, G_VOLUME, "ft^3", "foot3");
		add(t, "in^3", in3, G_VOLUME, "in^3", "inch3");
		add(t, "L", 1.0 / 1000.0, G_VOLUME, "L", "liter", "litre");
		add(t, "gal", 231.0 * in3, G_VOLUME, "gal", "gallon");

		add(t, "N", FormalATM_newton(), G_FORCE, "N", "newton");
		add(t, "lbf", lbf, G_FORCE, "lbf", "pound_force");

		add(t, "J", FormalATM_joule(), G_ENERGY, "J", "joule");
		add(t, "ft-lbf", FormalATM_foot_pound_force(), G_ENERGY, "ft-lbf", "foot_pound_force");

		// Torques, which have the same unit as energy, but are not compatible with energy.
		add(t, "N-m", FormalATM_newton() * FormalATM_m(), G_TORQUE, "N-m");
		add(t, "lbf-ft", lbf * ft, G_TORQUE, "lbf-ft");

		add(t, "kg-m^2", FormalATM_kg() * FormalATM_m2(), G_MOMENT_OF_INERTIA, "kg-m^2");
		add(t, "slug-ft^2", slug * ft2, G_MOMENT_OF_INERTIA, "slug-ft^2");

		add(t, "A", 1.0, G_CURRENT, "A", "ampere");
		add(t, "W", 1.0, G_POWER, "W", "watt");
		add(t, "V", 1.0, G_VOLTAGE, "V", "volt");
		add(t, "C", 1.0, G_CHARGE, "C", "coulomb");
		add(t, "ohm", 1.0, G_RESISTANCE, "ohm");
		add(t, "F", 1.0, G_CAPACITANCE, "F", "farad");

		add(t, "Pa", pa, G_PRESSURE, "Pa", "pascal");
		add(t, "psi", lbf / in2, G_PRESSURE, "psi");
		add(t, "psf", lbf / ft2, G_PRESSURE, "psf");
		add(t, "atm", FormalATM_atm(), G_PRESSURE, "atm");
		add(t, "mmHg", mmHg, G_PRESSURE, "mmHg");
		add(t, "inHg", mmHg * inch / mm, G_PRESSURE, "inHg");
		add(t, "bar", bar, G_PRESSURE, "bar");
		add(t, "mbar", bar / 1000.0, G_PRESSURE, "mbar");

		add(t, "kg/m^3", 1.0, G_DENSITY, "kg/m^3");
		add(t, "slug/ft^3", slug / ft3, G_DENSITY, "slug/ft^3");
		add(t, "kg/m^3-s", 1.0, G_DENSITY_RATE, "kg/m^3-s");
		add(t, "slug/ft^3-s", slug / ft3, G_DENSITY_RATE, "slug/ft^3-s");

		table = &t;
	}
	return *table;
}

const UnitEntry* findUnit(const std::string& unit) {
	const UnitTable& t = unitTable();
	UnitTable::const_iterator it = t.find(unit);
	if (it == t.end()) {
		return 0;
	}
	return &(it->second);
}

}

// Returns the factor that converts a value in the unit to internal units. Returns 0.0
// for a string that is not a unit. The factors of degreeC and degreeF are -1.0 and -2.0,
// as in the Java version.
double Units::getFactor(const std::string& symbol) {
	const UnitEntry* e = findUnit(symbol);
	if (e == 0) {
		return 0.0;  // this is a special value that indicates an invalid unit
	}
	return e->factor;
}

bool Units::isUnit(const std::string& unit) {
	return getFactor(unit) != 0.0;
}

const std::string Units::canonical(const std::string& unit) {
	const UnitEntry* e = findUnit(unit);
	if (e == 0) {
		return "UNKNOWN_UNIT_" + unit;
	}
	return e->canonical;
}

bool Units::isCompatible(const std::string& unit1, const std::string& unit2) {
	const UnitEntry* e1 = findUnit(unit1);
	const UnitEntry* e2 = findUnit(unit2);
	if ((e1 != 0 && e1->group == G_UNSPECIFIED) || (e2 != 0 && e2->group == G_UNSPECIFIED)) {
		return true;
	}
	if (e1 == 0 || e2 == 0) {
		return false;
	}
	return e1->group == e2->group;
}

// Converts value canonical units to [symbol] units
double Units::to(const std::string& symbol, double value) {
	return to(Units::getFactor(symbol), value);
}

// Converts value canonical units to [symbol] units. As in the Java version, the
// factors of degreeC and degreeF use an offset.
double Units::to(const double symbol, const double value) {
	if (symbol == DEGREE_C) {
		return value / 1.0 - C_OFFSET;
	} else if (symbol == DEGREE_F) {
		return value / DEGREE_R - F_OFFSET;
	}
	return value / symbol;
}

double Units::from(const std::string& symbol, double value) {
	return from(Units::getFactor(symbol), value);
}

// As in the Java version, the factors of degreeC and degreeF use an offset.
double Units::from(const double symbol, const double value) {
	if (symbol == DEGREE_C) {
		return (value + C_OFFSET) * 1.0;
	} else if (symbol == DEGREE_F) {
		return (value + F_OFFSET) * DEGREE_R;
	}
	return symbol * value;
}

double Units::fromInternal(const std::string& defaultUnits, const std::string& units, double value) {
	if (units == "unspecified") {
		return from(getFactor(defaultUnits), value);
	} else {
		return value;
	}
}

std::string Units::str(const std::string& symbol, double value) {
	return str(symbol,value,Constants::get_output_precision());
}

std::string Units::strX(const std::string& symbol, double value) {
	std::ostringstream st;
	st << Units::to(symbol, value) << " [" << symbol << "]";
	return st.str();
}

std::string Units::str(const std::string& symbol, double value, int precision) {
	return FmPrecision(to(symbol, value),precision) + " [" + symbol + "]";
}

static void trimBuilder(std::string& sb) {
	char const* delims = " \t\r\n";

	// trim leading whitespace
	std::string::size_type notwhite = sb.find_first_not_of(delims);
	sb.erase(0, notwhite);

	// trim trailing whitespace
	notwhite = sb.find_last_not_of(delims);
	sb.erase(notwhite + 1);
}

std::string Units::cleanOnly(const std::string& unit) {

	std::string sb(unit);
	trimBuilder(sb);

	  int start_idx = sb.find_first_of("[");
	  if (start_idx >= 0) {
		  sb.erase(0,start_idx+1);
	  }
	  int end_idx = sb.find_first_of("]");
	  if (end_idx >= 0) {
		  sb.erase(end_idx);
	  }
	  trimBuilder(sb);

	return sb;
}

std::string Units::clean(const std::string& unit) {
	std::string sb(cleanOnly(unit));

	if (isUnit(sb)) {
		return sb;
	} else {
		return "unspecified";
	}
}

double Units::parse(const std::string& s) {
	return parse(s,0.0);
}

double Units::parse(const string& str, double default_value) {
	  	return parse("internal", str, default_value);
}

double Units::parse(const std::string& defaultUnitsFrom, const std::string& str) {
	  return parse(defaultUnitsFrom, str, 0.0);
  }


#if defined(_MSC_VER)

double getd(string str, double def) {
	std::istringstream stream;
	stream.str(str);
	double d;
	stream >> d;
	if (stream.fail()) {
		return def;
	}
	return d;
}


double Units::parse(const string& defaultUnitsFrom, const std::string& s, double default_value) {
	double ret = 0.0;
	std::smatch m;
	std::regex numre("\\s*([-+0-9\\.]+)\\s*\\[?\\s*([/^_a-zA-Z0-9]*)\\s*\\]?\\s*$"); //(.*)");   We want to add this unicode character \u00B0 (the degree symbol) to the units part
	//Java: Pattern.compile("\\s*([-+0-9\\.]+)\\s*\\[?\\s*([-\\/^_a-zA-Z0-9\\u00B0]*).*");

	std::regex_match(s, m, numre);
	std::smatch group(m);
	if (group.size() > 0) { // should always be two groups if the regex was matched at all!
		std::string m1(group[1]);
		std::string unit = Units::cleanOnly(group[2]);

		// The logic here can be debated.  What should be returned when
		// an invalid value or invalid unit is provided?  If parse("ft", "10 fjkdsj", 5)
		// is called, what should be returned? Units.from("ft", 10) or Units.from("ft", 5)?
		// I chose Units.from("ft", 10) because in the degenerate case of
		// parse("10 jfkdjks", 5)--that is, with an implied default unit of "internal"--
		// returning 10 seems more correct than returning 5.
		//
		//   supplied                returned (aka converted)
		//   value        unit       value          unit
		//   -----        ----       -----          ----
		//   valid        valid      suppliedvalue  suppliedunit
		//   valid        invalid    suppliedvalue  defunit
		//   invalid      valid      defvalue       defunit
		//   invalid      invalid    defvalue       defunit
		//   illformed               defvalue       defunit

		if (Util::is_double(m1)) {
			ret = Util::parse_double(m1));
			if (Units::isUnit(unit)) {
				ret = Units::from(unit, dbl);
			} else {
				ret = Units::from(defaultUnitsFrom, dbl);
			}
		} else {  // no value
			ret = Units::from(defaultUnitsFrom, default_value);
		}

	} else { // no match
		ret = Units::from(defaultUnitsFrom, default_value);
	}

	return ret;
}

std::string Units::parseUnits(const std::string& s) {
	std::string unit = "unspecified";
	std::smatch m;
	std::regex numre("\\s*([-+0-9\\.]+)\\s*\\[?\\s*([/^_a-zA-Z0-9]*)\\s*\\]?\\s*$"); //(.*)");   We want to add this unicode character \u00B0 (the degree symbol) to the units part
	//Java: Pattern.compile("\\s*([-+0-9\\.]+)\\s*\\[?\\s*([-\\/^_a-zA-Z0-9\\u00B0]*).*");
	std::regex_match(s, m, numre);
	std::smatch group(m);
	if (group.size() > 0) {
		unit = Units::clean(group[2]);
	}
	return unit;
}

#else

double Units::parse(const string& defaultUnitsFrom, const std::string& s, double default_value) {
	double ret = Units::from(defaultUnitsFrom,default_value);
	regex_t regex;
	int reti;
	char msgbuf[100];

	/* Compile regular expression, use C regular expression library */
	reti = regcomp(&regex, "^[[:blank:]]*([-+0-9\\.]+)[[:blank:]]*\\[?[[:blank:]]*([-\\/^_a-zA-Z0-9]*).*", REG_EXTENDED); //[[:blank:]]*\\]?(.*)", REG_EXTENDED);
	//Java: Pattern.compile("\\s*([-+0-9\\.]+)\\s*\\[?\\s*([-\\/^_a-zA-Z0-9\\u00B0]*).*");
	if (reti != 0) {
		fdln("Could not compile regex\n");
		//		DebugSupport::halt();
	}

	/* Execute regular expression */
	regmatch_t matchptr[4];
	reti = regexec(&regex, s.c_str(), 4, matchptr, 0);
	if (!reti) {
		char match[100];
		int numchars;

		// Match #1
		numchars = (int)matchptr[1].rm_eo - (int)matchptr[1].rm_so;
		strncpy(match,s.c_str()+matchptr[1].rm_so,numchars);
		match[numchars] = '\0';
		string m1(match);
		//fpln("match="+m1);

		// Match #2
		numchars = (int)matchptr[2].rm_eo - (int)matchptr[2].rm_so;
		strncpy(match,s.c_str()+matchptr[2].rm_so,numchars);
		match[numchars] = '\0';
		string m2(match);
		//fpln("match2="+m2);
		std::string unit = Units::cleanOnly(m2);
		//fpln("match22="+unit);

		// The logic here can be debated.  What should be returned when
		// an invalid value or invalid unit is provided?  If parse("ft", "10 fjkdsj", 5)
		// is called, what should be returned? Units.from("ft", 10) or Units.from("ft", 5)?
		// I chose Units.from("ft", 10) because in the degenerate case of
		// parse("10 jfkdjks", 5)--that is, with an implied default unit of "internal"--
		// returning 10 seems more correct than returning 5.
		//
		//   supplied                returned (aka converted)
		//   value        unit       value          unit
		//   -----        ----       -----          ----
		//   valid        valid      suppliedvalue  suppliedunit
		//   valid        invalid    suppliedvalue  defunit
		//   invalid      valid      defvalue       defunit
		//   invalid      invalid    defvalue       defunit
		//   illformed               defvalue       defunit

		if (Util::is_double(m1)) {
			double dbl = Util::parse_double(m1);
			if (Units::isUnit(unit)) {
				ret = Units::from(unit, dbl);
			} else {
				ret = Units::from(defaultUnitsFrom, dbl);
			}
		} else {
			//return the default value
		}


		//fpln("ret "+Fm12(ret));
	} else if (reti == REG_NOMATCH) {
		// no match, return default value
	} else {
		regerror(reti, &regex, msgbuf, sizeof(msgbuf));
		string m1(msgbuf);
		fdln("Regex match failed: "+m1);
	}

	/* Free compiled regular expression if you want to use the regex_t again */
	regfree(&regex);
	return ret;
}

std::string Units::parseUnits(const std::string& s) {
	string ret("unspecified");
	regex_t regex;
	int reti;
	char msgbuf[100];

	/* Compile regular expression */
	//reti = regcomp(&regex, "^[[:blank:]]*([-+0-9\\.]+)[[:blank:]]*\\[?[[:blank:]]*([/^_a-zA-Z0-9]*)[[:blank:]]*\\]?(.*)", REG_EXTENDED);
	reti = regcomp(&regex, "^[[:blank:]]*([-+0-9\\.]+)[[:blank:]]*\\[?[[:blank:]]*([-\\/^_a-zA-Z0-9]*).*", REG_EXTENDED); //[[:blank:]]*\\]?(.*)", REG_EXTENDED);
	if (reti != 0) {
		fdln("$$$ERROR$$$: Could not compile regex\n");
//		DebugSupport::halt();
	}

	/* Execute regular expression */
	regmatch_t matchptr[4];
	char match[100];

	//fpln("input X"+s+"X");
	reti = regexec(&regex, s.c_str(), 4, matchptr, 0);
	if (!reti) {
		int numchars;

		// Match #2
		numchars = (int)matchptr[2].rm_eo - (int)matchptr[2].rm_so;
		strncpy(match,s.c_str()+matchptr[2].rm_so,numchars);
		match[numchars] = '\0';
		ret = match;
		ret = Units::clean(ret);
		//fpln("match2 "+ret);
	} else if (reti == REG_NOMATCH) {
		// no match, return default value
	} else {
		regerror(reti, &regex, msgbuf, sizeof(msgbuf));
		fprintf(stderr, "$$$ERROR$$$ Regex match failed line 673: %s\n", msgbuf);
//		DebugSupport::halt();
	}

	/* Free compiled regular expression if you want to use the regex_t again */
	regfree(&regex);
	return ret;
}
#endif
