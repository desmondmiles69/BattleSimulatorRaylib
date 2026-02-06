#pragma once
#include "UniqueAttack.h"

namespace s
{
	class GuerillaAttack : public UniqueAttack
	{
	public:
		GuerillaAttack();
		~GuerillaAttack();

		virtual void Attack(int damage) override;
	};
}

