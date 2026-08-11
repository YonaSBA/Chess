#pragma once

#include "Rook.h"
#include "Bishop.h"

class Queen : public Piece
{
public:
	Queen();
	~Queen();

	const int isLegalMove(const Board* board, const Square src, const Square dst) const;
};