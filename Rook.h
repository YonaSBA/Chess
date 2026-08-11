#pragma once

#include "Piece.h"

class Rook : public Piece
{
public:
	Rook();
	~Rook();

	const int isLegalMove(const Board* board, const Square src, const Square dst) const;
};