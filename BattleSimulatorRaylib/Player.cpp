#include <iostream>
#include <cstdlib>

#include "Player.h"
#include "Managers/GridManager.h"
#include "Factories/SoldierFactory.h"
#include "Collectibles/Collectibles.h"
#include "Factories/CollectiblesFactory.h"
#include "Soldiers/Spy.h"
#include "Soldiers/Marine.h"
#include "Soldiers/GreenBeret.h"
#include "Soldiers/Sniper.h"

namespace s
{
	Player::Player(SoldierFactory* soldierFactory, GridManager* gridManager, CollectiblesFactory* collectiblesFactory, int playerNumber)
		: _soldierFactory{ soldierFactory },
		_gridManager{ gridManager },
		_playerNumber{ playerNumber },
		_collectiblesFactory { collectiblesFactory }

	{
	}

	void Player::CreateArmy()
	{
		Soldier* newSoldier = nullptr;
		int count = 0;

		std::cout << "Player " << _playerNumber << " Army" << std::endl;
		while (count < 20)
		{
			SoldierType soldierType = static_cast<SoldierType>(std::rand() % static_cast<int>(SoldierType::Default));
			Position positionToSpawn = _gridManager->GetValidPosition(_playerNumber);

			switch (soldierType)
			{
			case SoldierType::GreenBeretType:
				newSoldier = _soldierFactory->CreateSoldier<GreenBeret>();
				std::cout << "Created a soldier of type Green Beret at position {" << positionToSpawn.x << ", " << positionToSpawn.y << "}" << std::endl;
				break;
			case SoldierType::MarineType:
				newSoldier = _soldierFactory->CreateSoldier<Marine>();
				std::cout << "Created a soldier of type Marine at position {" << positionToSpawn.x << ", " << positionToSpawn.y << "}" << std::endl;
				break;
			case SoldierType::SniperType:
				newSoldier = _soldierFactory->CreateSoldier<Sniper>();
				std::cout << "Created a soldier of type Sniper at position {" << positionToSpawn.x << ", " << positionToSpawn.y << "}" << std::endl;
				break;
			case SoldierType::SpyType:
				newSoldier = _soldierFactory->CreateSoldier<Spy>();
				std::cout << "Created a soldier of type Spy at position {" << positionToSpawn.x << ", " << positionToSpawn.y << "}" << std::endl;
				break;
			default:
				std::cout << "Please provide a valid Soldier type" << std::endl;
				break;
			}

			_soldiersList.push_back(newSoldier);
			newSoldier->SetPosition(positionToSpawn);
			Position position = newSoldier->GetSoldierPosition();
			++count;
		}
	}

	void Player::AttackEnemyPlayer(Player* enemyPlayer)
	{
		for (int i = 0; i < _soldiersList.size(); i++)
		{
			for (int j = 0; j < enemyPlayer->GetSoldiers().size(); j++)
			{
				Soldier* enemySoldier = enemyPlayer->GetSoldiers()[j];
				float distance = _gridManager->GetDistance(_soldiersList[i]->GetSoldierPosition(), enemySoldier->GetSoldierPosition());

				if (distance <= _soldiersList[i]->GetSoldierRange())
				{
					std::cout << "Player " << _playerNumber << "'s ";
					_soldiersList[i]->Attack();
					std::cout << "Player " << enemyPlayer->GetPlayerNumber() << "'s ";
					enemySoldier->TakeDamage(_soldiersList[i]->GetDamage());

					if (enemySoldier->GetSoldierHealth() <= 0)
					{
						std::cout << "Enemy soldier " << enemySoldier->GetSoldierType() << " is dead gg" << std::endl;
						enemyPlayer->RemoveDeadSoldier(enemySoldier);
					}
				}
			}
		}
	}

	void Player::RemoveDeadSoldier(Soldier* soldierToRemove)
	{
		Position soldierPosition = soldierToRemove->GetSoldierPosition();
		_gridManager->RemoveOccupiedPosition(soldierPosition);

		delete soldierToRemove;
		_soldiersList.erase(std::remove_if(_soldiersList.begin(), _soldiersList.end(), [soldierToRemove](Soldier* soldier) { return soldierToRemove == soldier; }), _soldiersList.end());
		soldierToRemove = nullptr;
	}

	void Player::PickUpCollectibles(std::vector<Collectibles*> const &collectiblesList)
	{
		for (Soldier* soldier : _soldiersList)
		{
			for (Collectibles* collectible : collectiblesList)
			{
				float distanceToCollectible = _gridManager->GetDistance(soldier->GetSoldierPosition(), collectible->GetCollectiblePosition());
				if (distanceToCollectible <= soldier->GetSoldierRange())
				{
					soldier->PickUpCollectible(collectible);
					_collectiblesFactory->DestroyCollectible(collectible);
				}
			}
		}
	}

	Player::~Player()
	{
		for (int i = 0; i < _soldiersList.size(); i++)
		{
			delete _soldiersList[i];
			_soldiersList[i] = nullptr;
		}
	}


}
