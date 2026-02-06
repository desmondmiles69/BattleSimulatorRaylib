#include <iostream>

#include "SpecialGuerillaAttack.h"

namespace s
{
	SpecialGuerillaAttack::SpecialGuerillaAttack() : UniqueAttack(AttackType::SpecialGuerilla)
	{
	}

	SpecialGuerillaAttack::~SpecialGuerillaAttack()
	{
	}

	void SpecialGuerillaAttack::Attack(int damage)
	{
		std::cout << "Special Guerilla attack called with damage " << damage << std::endl;
	}
}
