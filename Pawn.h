#pragma once

#include "Piece.h"

class Pawn : public Piece
{
public:
	Pawn(const string color);
	~Pawn();

	const bool isFirstMove(const Square src) const;
	const int isLegalMove(const Board* board, const Square src, const Square dst) const;

private:
	const string _color;
};