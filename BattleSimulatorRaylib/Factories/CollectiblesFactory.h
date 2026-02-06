#pragma once
#include <vector>

namespace s
{
	class Collectibles;
	class GridManager;

	class CollectiblesFactory
	{
	public:
		CollectiblesFactory(GridManager* gridManager);
		template<typename CollectibleType>
		Collectibles* CreateCollectible();
		void SpawnCollectibles(int numberOfcollectibles);

		std::vector<Collectibles*> GetSpawnedCollectibles() { return _spawnedCollectibles; }
		void DestroyCollectible(Collectibles* collectible);
	private:
		std::vector<Collectibles*> _spawnedCollectibles;
		GridManager* _gridManager;
	};

	template<typename CollectibleType>
	Collectibles* CollectiblesFactory::CreateCollectible()
	{
		Collectibles* newCollectible{ new CollectibleType{} };
		_spawnedCollectibles.push_back(newCollectible);
		return newCollectible;
	}
}


