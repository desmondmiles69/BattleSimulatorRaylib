#include <iostream>

#include "Spy.h"
#include "../Attacks/AmbushGuerillaAttack.h"

namespace s
{
	Spy::Spy():Soldier(60, 70, new AmbushGuerillaAttack(), SoldierType::SpyType, 4, 3)
	{

	}

	void Spy::Attack()
	{
		std::cout << "Spy is attacking " << std::endl;
		_uniqueAttack->Attack(_damageToDeal);
	}

	void Spy::TakeDamage(int damage)
	{
		if (_health > 0)
		{
			std::cout << "Spy took damage " << damage << std::endl;
			_health -= damage;
		}
	}

	std::string Spy::GetSoldierType()
	{
		return "Spy";
	}

	Spy::~Spy()
	{
		delete _uniqueAttack;
		_uniqueAttack = nullptr;
	}


}
