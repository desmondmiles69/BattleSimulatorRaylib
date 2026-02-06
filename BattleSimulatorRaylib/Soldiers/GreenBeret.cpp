#include <iostream>

#include "GreenBeret.h"
#include "GuerillaAttack.h"

namespace s
{
	GreenBeret::GreenBeret():Soldier(100, 50, new GuerillaAttack(), SoldierType::GreenBeretType, 5, 2)
	{
	}

	void GreenBeret::Attack()
	{
		std::cout << "Green beret is attacking. ";
		_uniqueAttack->Attack(_damageToDeal);
	}

	void GreenBeret::TakeDamage(int damage)
	{
		if (_health > 0)
		{
			std::cout << "Green Beret took damage " << damage << std::endl;
			_health -= damage;
		}
	}

	std::string GreenBeret::GetSoldierType()
	{
		return "Green Beret";
	}

	GreenBeret::~GreenBeret()
	{
		delete _uniqueAttack;
		_uniqueAttack = nullptr;
	}
}
