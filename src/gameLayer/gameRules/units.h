#pragma once
#include <string>
#include <cstdint>

enum elements
{
	elementNone = 0,
	elementFire,
	elementWater,
	elementEarth,
	elementIce,
};

struct Unit
{
	Unit() {};

	Unit(
		const char *name,
		const char *texture,
		std::int16_t life,
		std::int16_t attack,
		std::int8_t element,
		std::int8_t cost ) : name(name), texture(texture),
		maxLife(life), life(life),
		attack(attack), element(element), cost(cost)
	{}


	std::string name = "";
	std::string texture = "";
	
	std::int16_t maxLife = 0;
	std::int16_t life = 0;
	std::int16_t attack = 0;

	std::int8_t element = 0;

	std::int8_t cost = 0;


	enum
	{
		noUnit,

		fireSlime,
		waterSlime,
		smallPine,
		snowMan,
		acaciaFighter,

		UnitsCount

	};


};

Unit getUnit(int type);