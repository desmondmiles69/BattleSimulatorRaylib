#pragma once
#include<string>

#include "../Managers/GridManager.h"

namespace s
{
	enum class SoldierType
	{
		GreenBeretType,
		MarineType,
		SpyType,
		SniperType,
		Default
	};

	class UniqueAttack;
	class Collectibles;
	class Soldier
	{
	public:
		Soldier(int health, int damageTodeal, UniqueAttack* uniqueAttack, SoldierType soldierType, float range, float speed);
		virtual ~Soldier();

		void SetPosition(Position position) { _soldierPosition = position; }
		Position GetSoldierPosition() { return _soldierPosition; }
		float GetSoldierRange() { return _range; }
		int GetDamage() { return _damageToDeal; }
		int GetSoldierHealth() { return _health; }
		float GetSoldierSpeed() { return _speed; }

		void PickUpCollectible(Collectibles* collectible);

		virtual void Attack() = 0;
		virtual void TakeDamage(int damage) = 0;
		virtual std::string GetSoldierType() = 0;
		SoldierType soldierType;

	protected:
		int _health;
		int _damageToDeal;
		UniqueAttack* _uniqueAttack;
		Position _soldierPosition;
		float _range;
		float _speed;
	};
}

