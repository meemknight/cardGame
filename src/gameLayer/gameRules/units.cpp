#include "units.h"
#include <platformTools.h>


Unit allUnits[]{
	
	Unit{},
	Unit{"Fire Slime", "fireSlime", 1, 1, elementFire, 1},
	Unit{"Water Slime", "waterSlime", 1, 1, elementWater, 1},
	Unit{"Small Pine", "smallPine", 3, 2, elementEarth, 2},
	Unit{"Snow Man", "snowMan", 2, 2, elementIce, 2},
	Unit{"Akacia Fighter", "akaciaFighter", 3, 3, elementEarth, 3},

};

static_assert(sizeof(allUnits) / sizeof(Unit) == Unit::UnitsCount, "");


Unit getUnit(int type)
{
	permaAssertDevelopement(type >= 0);
	permaAssertDevelopement(type < Unit::UnitsCount);

	if (type < 0) { return {}; }
	if (type >= Unit::UnitsCount) { return {}; }


	return allUnits[type];
}