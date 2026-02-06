#pragma once
#include "UniqueAttack.h"

namespace s
{
	class SnipAttack : public UniqueAttack
	{
	public:
		SnipAttack();
		~SnipAttack();

		virtual void Attack(int damage) override;
	};
}

