#pragma once

#include "Piece.h"

class Knight : public Piece
{
public:
	Knight();
	~Knight();
	
	const int isLegalMove(const Board* board, const Square src, const Square dst) const;
};