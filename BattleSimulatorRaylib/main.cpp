#include<iostream>
#include<vector>

#include "raylib.h"

#include "Soldiers/Soldier.h"
#include "Player.h"
#include "Factories/SoldierFactory.h"
#include "Factories/CollectiblesFactory.h"
#include "Managers/GridManager.h"

int main()
{
	bool endGame = false;
	int playerInput = 0;
	std::vector<s::Player*> players;

	s::SoldierFactory* soldierFactory = new s::SoldierFactory();
	s::GridManager* gridManager = new s::GridManager(100, 100, 10);
	s::CollectiblesFactory* collectiblesFactory = new s::CollectiblesFactory(gridManager);
	std::srand(static_cast<unsigned>(time(NULL)));

	s::Player* player1 = new s::Player(soldierFactory, gridManager, collectiblesFactory, 1);
	players.push_back(player1);
	s::Player* player2 = new s::Player(soldierFactory, gridManager, collectiblesFactory, 2);
	players.push_back(player2);

	InitWindow(1000, 1000, "Cpp Assingment");
	SetTargetFPS(60);

	//Initialize
	std::cout << "------------------Creating Armys-------------------" << std::endl;
	for (int i = 0; i < players.size(); i++)
	{
		players[i]->CreateArmy();
		playerInput = 1;
	}

	collectiblesFactory->SpawnCollectibles(40);

	//Game Loop
	std::cout << std::endl;
	std::cout << "------------To continue press 1. To exit press 0------------------" << std::endl;
	while (!WindowShouldClose())
	{
		//HandleInputs
		int keyPressed = GetKeyPressed();

		switch (keyPressed)
		{
		case KEY_ONE:
			for (int i = 0; i < players.size(); i++)
			{
				std::cout << std::endl;
				std::cout << "------------Player " << i + 1 << " turn.----------------" << std::endl;
				int nextPlayerIndex = (i + 1) % players.size();
				players[i]->AttackEnemyPlayer(players[nextPlayerIndex]);
				players[i]->PickUpCollectibles(collectiblesFactory->GetSpawnedCollectibles());
				//move soldiers 
				// Updating positions
				gridManager->MoveSoldiers(players[i]);
			}
			std::cout << std::endl;
			std::cout << "------------To continue press 1. To exit press 0------------------" << std::endl;
			break;
		case KEY_ZERO:
			CloseWindow();
			break;
		}

		//Draw
		BeginDrawing();
		ClearBackground(WHITE);
		gridManager->DrawGrid();
		gridManager->DrawPlayerSoldiers(player1);
		gridManager->DrawPlayerSoldiers(player2);
		gridManager->DrawCollectibles();

		EndDrawing();
	}
	CloseWindow();

	//Destroy all players, managers and factories
	for (int i = 0; i < players.size(); i++)
	{
		delete players[i];
		players[i] = nullptr;
	}

	delete soldierFactory;
	soldierFactory = nullptr;

	delete collectiblesFactory;
	collectiblesFactory = nullptr;

	delete gridManager;
	gridManager = nullptr;

}