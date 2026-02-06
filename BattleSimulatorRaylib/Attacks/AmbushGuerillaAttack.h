#pragma once
#include "UniqueAttack.h"

namespace s
{
	class AmbushGuerillaAttack : public UniqueAttack
	{
	public:
		AmbushGuerillaAttack();
		virtual void Attack(int damage) override;
	private:

	};
}

