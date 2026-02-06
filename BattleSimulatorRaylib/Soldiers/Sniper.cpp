#include <iostream>

#include "Sniper.h"
#include "SnipAttack.h"

namespace s
{
	Sniper::Sniper():Soldier(100, 50, new SnipAttack(), SoldierType::SniperType, 15, 3)
	{
	}
	void Sniper::Attack()
	{
		std::cout << "Sniper is attacking " << std::endl;
		_uniqueAttack->Attack(_damageToDeal);
	}

	void Sniper::TakeDamage(int damage)
	{
		if (_health > 0)
		{
			std::cout << "Sniper took damage " << damage << std::endl;
			_health -= damage;
		}
	}

	std::string Sniper::GetSoldierType()
	{
		return "Sniper";
	}

	Sniper::~Sniper()
	{
		delete _uniqueAttack;
		_uniqueAttack = nullptr;
	}
}
