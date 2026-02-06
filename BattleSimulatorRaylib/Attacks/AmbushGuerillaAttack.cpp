#include "AmbushGuerillaAttack.h"
#include "iostream"

namespace s
{
	AmbushGuerillaAttack::AmbushGuerillaAttack():UniqueAttack(AttackType::AmbushGuerilla)
	{
	}

	void AmbushGuerillaAttack::Attack(int damage)
	{
		std::cout << "Ambush Attack called with damage " << damage << std::endl;
	}
}
