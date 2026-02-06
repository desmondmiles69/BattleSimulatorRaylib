#include "Collectibles.h"

namespace s
{
	Collectibles::Collectibles(CollectibleType collectibleType) :
		_collectiblePosition{},
		_collectibleType{collectibleType}
	{
	}

	Collectibles::~Collectibles()
	{
	}
}

