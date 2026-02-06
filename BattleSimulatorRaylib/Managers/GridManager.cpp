#include <cstdlib>
#include <iostream>
#include <cmath>

#include "GridManager.h"
#include "../Soldiers/Soldier.h"
#include "../PLayer.h"

namespace s
{
	GridManager::GridManager(int maxRows, int maxCols, int cellWidth) :
		_maxRows(maxRows),
		_maxcols(maxCols),
		_occupiedPositions{},
		_collectiblesPositions{},
		_cellWidth(cellWidth)
	{

	}

	GridManager::~GridManager()
	{
	}

	Position GridManager::GetValidPosition(int playerNumber)
	{
		switch (playerNumber)
		{
		case 1:
			//spawn soldiers for player 1 in cols 0-499
			return CalculateRandomSoldierPosition(0, (_maxcols / 2) - 1);
		case 2:
			//spawn soldiers for player 2 in cols 500-999
			return CalculateRandomSoldierPosition((_maxcols / 2), _maxcols - 1);
		}

		return Position{};
	}

	bool GridManager::IsPositionOccupied(Position positionToCheck)
	{
		bool result = std::find_if(_occupiedPositions.begin(), _occupiedPositions.end(), [positionToCheck](Position pos) { return (positionToCheck.x == pos.x && positionToCheck.y == pos.y); }) != _occupiedPositions.end();
		return result;
	}

	void GridManager::RemoveOccupiedPosition(Position& positionToRemove)
	{
		_occupiedPositions.erase(std::remove_if(_occupiedPositions.begin(), _occupiedPositions.end(), [positionToRemove](const Position& position) { return positionToRemove.x == position.x && positionToRemove.y == position.y; }), _occupiedPositions.end());
	}

	Position GridManager::GetRandomPosition()
	{
		Position randomPosition{};
		randomPosition.x = std::rand() % _maxRows;
		randomPosition.y = std::rand() % _maxcols;

		return randomPosition;
	}

	void GridManager::AddCollectible(Position collectible)
	{
		_collectiblesPositions.push_back(collectible);
	}

	void GridManager::RemoveCollectible(Position collectiblePositionToRemove)
	{
		_collectiblesPositions.erase(std::remove_if(_collectiblesPositions.begin(), _collectiblesPositions.end(), [collectiblePositionToRemove](const Position& position) { return collectiblePositionToRemove.x == position.x && collectiblePositionToRemove.y == position.y; }), _collectiblesPositions.end());
	}

	float GridManager::GetDistance(Position position1, Position position2)
	{
		float distance = (float)std::sqrt(std::pow((position2.x - position1.x), 2) + std::pow((position2.y - position1.y), 2));
		return distance;
	}

	void GridManager::MoveSoldiers(Player* player)
	{
		for (int i = 0; i < player->GetSoldiers().size(); i++)
		{
			Position newSoldierPosition{};
			Soldier* currentSoldier = player->GetSoldiers()[i];
			Position currentSoldierPosition = currentSoldier->GetSoldierPosition();
			RemoveOccupiedPosition(currentSoldierPosition);

			switch (player->GetPlayerNumber())
			{
			case 1:
				for (int i = 1; i <= currentSoldier->GetSoldierSpeed(); i++)
				{
					newSoldierPosition = { currentSoldierPosition.x, currentSoldierPosition.y += i };
					if (IsPositionOccupied(newSoldierPosition))
					{
						//Don't move forward if the position is already occupied                  
						break;
					}
				}
				break;
			case 2:
				for (int i = 1; i <= currentSoldier->GetSoldierSpeed(); i++)
				{
					newSoldierPosition = { currentSoldierPosition.x, currentSoldierPosition.y -= i };
					if (IsPositionOccupied(newSoldierPosition))
					{
						//Don't move forward if the position is already occupied
						break;
					}
				}
				break;
			default:
				std::cout << "Provide a valid player" << std::endl;
				break;
			}

			currentSoldier->SetPosition(newSoldierPosition);
			_occupiedPositions.push_back(newSoldierPosition);
		}
	}

	void GridManager::DrawGrid()
	{
		for (int i = 0; i < _maxRows; i++)
		{
			for (int j = 0; j < _maxcols; j++)
			{
				DrawCell(j, i, BLACK);
			}
		}
	}

	void GridManager::DrawCell(int x, int y, Color color)
	{
		DrawRectangle(x * _cellWidth + 1, y * _cellWidth + 1, _cellWidth - 1, _cellWidth - 1, color);
	}

	void GridManager::DrawCollectibles()
	{
		for (Position collectiblePosition : _collectiblesPositions)
		{
			DrawCell(collectiblePosition.y, collectiblePosition.x, YELLOW);
		}
	}

	void GridManager::DrawPlayerSoldiers(Player* player)
	{
		for (Soldier* soldier : player->GetSoldiers())
		{
			Position soldierPosition = soldier->GetSoldierPosition();

			switch (player->GetPlayerNumber())
			{
			case 1:
				DrawCell(soldierPosition.y, soldierPosition.x, RED);
				break;
			case 2:
				DrawCell(soldierPosition.y, soldierPosition.x, GREEN);
				break;
			default:
				std::cout << "Provide a valid player " << std::endl;
				break;
			}
		}
	}
	 
	Position GridManager::CalculateRandomSoldierPosition(int minCols, int maxCols)
	{
		Position validPosition{ 0, 0 };

		for (int i = 0; i < _maxRows * maxCols; i++)
		{
			validPosition.x = std::rand() % _maxRows;
			validPosition.y = minCols + (std::rand() % (maxCols - minCols + 1));

			if (_occupiedPositions.size() == 0)
			{
				_occupiedPositions.push_back(validPosition);
				return validPosition;
			}

			if (!IsPositionOccupied(validPosition))
			{
				_occupiedPositions.push_back(validPosition);
				return validPosition;
			}
		}

		std::cout << "Cannot place more soldiers all positions occupied" << std::endl;

		return validPosition;
	}


}
