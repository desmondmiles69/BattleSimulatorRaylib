#include <iostream>

#include "SnipAttack.h"


namespace s
{
	SnipAttack::SnipAttack() : UniqueAttack(AttackType::Snipe)
	{
	}

	SnipAttack::~SnipAttack()
	{
	}

	void SnipAttack::Attack(int damage)
	{
		std::cout << "Snipe attack called with damage " << damage << std::endl;
	}
}
