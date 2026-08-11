#include "King.h"

King::King() {}

King::~King() {}

const int King::isLegalMove(const Board* board, const Square src, const Square dst) const
{
	return dst == Square(src.first + 1, src.second) ||
		   dst == Square(src.first - 1, src.second) ||
		   dst == Square(src.first, src.second + 1) ||
		   dst == Square(src.first, src.second - 1) ||
		   dst == Square(src.first + 1, src.second + 1) ||
	       dst == Square(src.first + 1, src.second - 1) ||
		   dst == Square(src.first - 1, src.second + 1) ||
		   dst == Square(src.first - 1, src.second - 1) ? ResponseCodes::SUCCESS : ResponseCodes::ILLIGAL;
}