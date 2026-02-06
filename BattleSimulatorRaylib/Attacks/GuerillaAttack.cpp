#include "GuerillaAttack.h"
#include <iostream>

namespace s
{
	GuerillaAttack::GuerillaAttack() : UniqueAttack(AttackType::Guerilla)
	{
	}

	GuerillaAttack::~GuerillaAttack()
	{
	}

	void GuerillaAttack::Attack(int damage)
	{
		std::cout << "Guerilla attack called with damage " << damage << std::endl;
	}
}
