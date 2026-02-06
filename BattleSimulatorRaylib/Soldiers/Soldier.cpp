#include <iostream>

#include "Soldier.h"
#include "../Attacks/UniqueAttack.h"
#include "../Collectibles/Collectibles.h"

namespace s
{
	Soldier::Soldier(int health, int damageTodeal, UniqueAttack* uniqueAttack, SoldierType soldierType, float range, float speed):
		_health{health},
		_damageToDeal{damageTodeal},
		_uniqueAttack{uniqueAttack},
		soldierType{soldierType},
		_soldierPosition{},
		_range{range},
		_speed{speed}
	{
	}

	Soldier::~Soldier()
	{
	}

	void Soldier::PickUpCollectible(Collectibles* collectible)
	{
		switch (collectible->GetCollectibleType())
		{
		case CollectibleType::Armor:
			break;
		case CollectibleType::AttackBooster:
			_damageToDeal += 30;
			break;
		case CollectibleType::HealthBuster:
			_health += 100;
			break;
		}
	}
}
