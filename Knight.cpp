#include "Knight.h"

Knight::Knight() {}

Knight::~Knight() {}

const int Knight::isLegalMove(const Board* board, const Square src, const Square dst) const
{
	return abs(dst.first - src.first) == 2 && abs(dst.second - src.second) == 1 ||
		   abs(dst.first - src.first) == 1 && abs(dst.second - src.second) == 2 ? ResponseCodes::SUCCESS : ResponseCodes::ILLIGAL;
}