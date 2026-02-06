#include<iostream>

#include "CollectiblesFactory.h"
#include "../Collectibles/Collectibles.h"
#include "../Collectibles/ArmorCollectible.h"
#include "../Collectibles/HealthBusterCollectible.h"
#include "../Collectibles/AttackBoosterCollectible.h"

namespace s
{
	CollectiblesFactory::CollectiblesFactory(GridManager* gridManager):
		_gridManager{gridManager}
	{
	}

	void CollectiblesFactory::SpawnCollectibles(int numberOfCollectibles)
	{
		int count = 0;
		std::cout << std::endl << "--------------------Collectibles-----------------------" << std::endl;
		_spawnedCollectibles.clear();

		while (count <= numberOfCollectibles)
		{
			++count;
			CollectibleType collectiblesType = static_cast<CollectibleType>(std::rand() % static_cast<int>(CollectibleType::Default));
			Collectibles* newcollectible{};
			Position collectiblePosition = _gridManager->GetRandomPosition();

			switch (collectiblesType)
			{
			case CollectibleType::Armor:
				newcollectible = CreateCollectible<ArmorCollectible>();
				std::cout << count << " Created collectible of type Armor" << std::endl;
				break;
			case CollectibleType::AttackBooster:
				newcollectible = CreateCollectible<AttackBoosterCollectible>();
				std::cout << count << " Created collectible of type Attack Booster" << std::endl;
				break;
			case CollectibleType::HealthBuster:
				newcollectible = CreateCollectible<HealthBusterCollectible>();
				std::cout << count << " Created collectible of type Health Buster" << std::endl;
				break;
			}
			newcollectible->SetCollectiblePosition(collectiblePosition);
			_gridManager->AddCollectible(collectiblePosition);
		}
	}

	void CollectiblesFactory::DestroyCollectible(Collectibles* collectibleToRemove)
	{
		_gridManager->RemoveCollectible(collectibleToRemove->GetCollectiblePosition());

		delete collectibleToRemove;
		_spawnedCollectibles.erase(std::remove_if(_spawnedCollectibles.begin(), _spawnedCollectibles.end(), [collectibleToRemove](Collectibles* collectible) { return collectibleToRemove == collectible; }), _spawnedCollectibles.end());
		collectibleToRemove = nullptr;
	}

}
