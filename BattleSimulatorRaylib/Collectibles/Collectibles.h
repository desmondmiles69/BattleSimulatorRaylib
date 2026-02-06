#pragma once
#include "../Managers/GridManager.h"

namespace s
{
	enum class CollectibleType
	{
		HealthBuster,
		Armor,
		AttackBooster,
		Default
	};

	class Collectibles
	{
	public:
		Collectibles(CollectibleType collectibleType);

		void SetCollectiblePosition(Position position){	_collectiblePosition = position;}
		Position GetCollectiblePosition() { return _collectiblePosition; }
		CollectibleType GetCollectibleType() { return _collectibleType; }

		virtual ~Collectibles();
	protected:
		Position _collectiblePosition;
		CollectibleType _collectibleType;
	};
}
