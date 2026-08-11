#pragma once

#include <cmath>

#include "Piece.h"

class Bishop : public Piece
{
public:
	Bishop();
	~Bishop();

	const int isLegalMove(const Board* board, const Square src, const Square dst) const;
};