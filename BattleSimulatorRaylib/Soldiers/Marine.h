#pragma once
#include "Soldier.h"

namespace s
{
	class Marine : public Soldier
	{
	public:
		Marine();

		virtual void Attack() override;
		virtual void TakeDamage(int damage) override;
		virtual std::string GetSoldierType() override;

		~Marine();
	};
}

