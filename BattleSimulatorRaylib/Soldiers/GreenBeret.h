#pragma once
#include "Soldier.h"

namespace s
{
	class GreenBeret : public Soldier
	{
	public:
		GreenBeret();

		virtual void Attack() override;
		virtual void TakeDamage(int damage) override;
		virtual std::string GetSoldierType() override;

		~GreenBeret();
	};
}

