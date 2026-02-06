#pragma once
#include<vector>
#include "raylib.h"

namespace s
{
	struct Position
	{
		int x;
		int y;
	};

	class Player;
	class Soldier;
	class GridManager
	{
	public:
		GridManager(int maxRows, int maxCols, int cellWidth);
		~GridManager();
		
		Position GetValidPosition(int playerNumber);
		bool IsPositionOccupied(Position positionToCheck);
		void RemoveOccupiedPosition(Position& positionToRemove);

		Position GetRandomPosition();
		void AddCollectible(Position collectible);
		void RemoveCollectible(Position collectiblePositionToRemove);

		float GetDistance(Position position1, Position position2);
		void MoveSoldiers(Player* player);

		void DrawGrid();
		void DrawCell(int x, int y, Color color);
		void DrawPlayerSoldiers(Player* player);
		void DrawCollectibles();

	private:
		int _maxRows;
		int _maxcols;
		int _cellWidth;
		std::vector<Position> _occupiedPositions;
		std::vector<Position> _collectiblesPositions;
		Position CalculateRandomSoldierPosition(int minCols ,int maxCols);
	};
}

