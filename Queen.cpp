#include "Queen.h"

Queen::Queen() {}

Queen::~Queen() {}

const int Queen::isLegalMove(const Board* board, const Square src, const Square dst) const
{
	return Rook().isLegalMove(board, src, dst) == ResponseCodes::SUCCESS || Bishop().isLegalMove(board, src, dst) == ResponseCodes::SUCCESS ? ResponseCodes::SUCCESS : ResponseCodes::ILLIGAL;
}