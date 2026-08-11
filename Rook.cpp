#include "Rook.h"
#include "Board.h"

Rook::Rook() {}

Rook::~Rook() {}

const int Rook::isLegalMove(const Board* board, const Square src, const Square dst) const
{
	int i;

	if (src.first == dst.first)
	{
		if (src.second > dst.second)
		{
			for (i = dst.second + 1; i < src.second; i++)
			{
				if (!board->isEmpty(Square(src.first, i)))
				{
					return ResponseCodes::ILLIGAL;
				}
			}
		}
		else
		{
			for (i = src.second + 1; i < dst.second; i++)
			{
				if (!board->isEmpty(Square(src.first, i)))
				{
					return ResponseCodes::ILLIGAL;
				}
			}
		}
	}
	else if (src.second == dst.second)
	{
		if (src.first > dst.first)
		{
			for (i = dst.first + 1; i < src.first; i++)
			{
				if (!board->isEmpty(Square(i, src.second)))
				{
					return ResponseCodes::ILLIGAL;
				}
			}
		}
		else
		{
			for (i = src.first + 1; i < dst.first; i++)
			{
				if (!board->isEmpty(Square(i, src.second)))
				{
					return ResponseCodes::ILLIGAL;
				}
			}
		}
	}
	else
	{
		return ResponseCodes::ILLIGAL;
	}

	return ResponseCodes::SUCCESS;
}