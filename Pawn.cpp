#include "Pawn.h"

Pawn::Pawn(const string color) : _color(color) {}

Pawn::~Pawn() {}

const bool Pawn::isFirstMove(const Square src) const
{
	return src.second == (_color == "black" ? 7 : 2);
}

const int Pawn::isLegalMove(const Board* board, const Square src, const Square dst) const
{
	if (_color == "black")
	{
		if (board->isEmpty(dst))
		{
			if (dst == Square(src.first, src.second - 1))
				return ResponseCodes::SUCCESS;
			else if (isFirstMove(src) && dst == Square(src.first, src.second - 2))
				return ResponseCodes::SUCCESS;
		}
		else if (board->isOpponent(src, dst) && (dst == Square(src.first - 1, src.second - 1) || dst == Square(src.first + 1, src.second - 1)))
			return ResponseCodes::SUCCESS;
	}
	else
	{
		if (board->isEmpty(dst))
		{
			if (dst == Square(src.first, src.second + 1))
				return ResponseCodes::SUCCESS;
			else if (isFirstMove(src) && dst == Square(src.first, src.second + 2))
				return ResponseCodes::SUCCESS;
		}
		else if (board->isOpponent(src, dst) && (dst == Square(src.first - 1, src.second + 1) || dst == Square(src.first + 1, src.second + 1)))
				return ResponseCodes::SUCCESS;
	}

	return ResponseCodes::ILLIGAL;
}