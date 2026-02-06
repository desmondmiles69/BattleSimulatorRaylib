#pragma once
#include<vector>

namespace s
{
	class Soldier;
	class SoldierFactory;
	class CollectiblesFactory;
	class Collectibles;
	class GridManager;

	class Player
	{
	public:
		Player(SoldierFactory* soldierFactory, GridManager* gridManager, CollectiblesFactory* collectiblesFactory, int playerNumber);
		void CreateArmy();

		void AttackEnemyPlayer(Player* enemyPlayer);
		void RemoveDeadSoldier(Soldier* soldier);
		void PickUpCollectibles(std::vector<Collectibles*> const &collectiblesList);

		std::vector<Soldier*> GetSoldiers() { return _soldiersList; }
		const int GetPlayerNumber() { return _playerNumber; }

		~Player();

	private:
		std::vector<Soldier*> _soldiersList;
		SoldierFactory* _soldierFactory;
		CollectiblesFactory* _collectiblesFactory;
		GridManager* _gridManager;
		int _playerNumber;
	};
}

