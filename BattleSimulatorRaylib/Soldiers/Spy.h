#pragma once
#include "Soldier.h"

namespace s
{
	class Spy : public Soldier
	{
	public:
		Spy();

		virtual void Attack() override;
		virtual void TakeDamage(int damage) override;
		virtual std::string GetSoldierType() override;

		~Spy();
	};
}

