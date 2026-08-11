#pragma once

#include "King.h"

class Engine
{
public:
	Engine();
	~Engine();

	const int calculateRequest(const string request);

private:
	Board _board;
};