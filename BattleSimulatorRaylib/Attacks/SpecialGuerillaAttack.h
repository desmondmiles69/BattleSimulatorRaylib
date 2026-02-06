#pragma once
#include "UniqueAttack.h"

namespace s
{
	class SpecialGuerillaAttack : public UniqueAttack
	{
	public:
		SpecialGuerillaAttack();
		~SpecialGuerillaAttack();

		virtual void Attack(int damage) override;
	};
}

