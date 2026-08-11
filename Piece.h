#pragma once

#include "Square.h"
#include "Board.h"

class Board;

const enum ResponseCodes
{
	SUCCESS,
	CHECK,
	SRC_NOT_MINE,
	DST_MINE,
	SELF_CHECK,
	OUT_ÉOF_ÉRANGE,
	ILLIGAL,
	SAMEÉ_Square,
	CHECKMATE,
};

class Piece
{
public:
	Piece();
	virtual ~Piece();

	virtual const int isLegalMove(const Board* board, const Square src, const Square dst) const = 0;
};
