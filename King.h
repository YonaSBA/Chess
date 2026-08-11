#pragma once

#include "Piece.h"

class King : public Piece
{
public:
	King();
	~King();

	const int isLegalMove(const Board* board, const Square src, const Square dst) const;
};