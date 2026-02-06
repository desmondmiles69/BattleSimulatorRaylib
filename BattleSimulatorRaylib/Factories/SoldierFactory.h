#pragma once
#include<vector>

namespace s
{
	class Soldier;
	class Player;

	class SoldierFactory
	{
		//Create and handle soldiers
	public:
		SoldierFactory();
		template<typename SoldierType>
		Soldier* CreateSoldier();
	private:
		std::vector<Soldier*> _spawnedSoldiers;
	};

	template<typename SoldierType>
	Soldier* SoldierFactory::CreateSoldier()
	{
		//Create and return a new created soldier
		Soldier* newSoldier{ new SoldierType{} };
		_spawnedSoldiers.push_back(newSoldier);
		return newSoldier;
	}
}

