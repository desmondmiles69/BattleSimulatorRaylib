#include<iostream>

#include "Marine.h"
#include "SpecialGuerillaAttack.h"

namespace s
{
	Marine::Marine() :Soldier(80, 60, new SpecialGuerillaAttack(), SoldierType::MarineType, 10, 3)
	{

	}

	void Marine::Attack()
	{
		std::cout << "Marine is attacking " << std::endl;
		_uniqueAttack->Attack(_damageToDeal);
	}

	void Marine::TakeDamage(int damage)
	{
		if (_health > 0)
		{
			std::cout << "Marine took damage " << damage << std::endl;
			_health -= damage;
		}
	}

	std::string Marine::GetSoldierType()
	{
		return "Marine";
	}

	Marine::~Marine()
	{
		delete _uniqueAttack;
		_uniqueAttack = nullptr;
	}
}
