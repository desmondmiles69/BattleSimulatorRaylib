#pragma once
#include "Soldier.h"

namespace s
{
	class Sniper : public Soldier
	{
	public:
		Sniper();

		virtual void Attack() override;
		virtual void TakeDamage(int damage) override;
		virtual std::string GetSoldierType() override;

		~Sniper();
	};
}

