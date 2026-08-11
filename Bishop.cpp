#include "Bishop.h"

Bishop::Bishop() {}

Bishop::~Bishop() {} 

const int Bishop::isLegalMove(const Board* board, const Square src, const Square dst) const
{
	int i, j;

	if (abs(src.first - dst.first) != abs(src.second - dst.second))
		return ResponseCodes::ILLIGAL;

	if (src.first < dst.first)
	{
		if (src.second < dst.second)
		{
			for (i = src.first + 1, j = src.second + 1; i < dst.first && j < dst.second; i++, j++)
			{
				if (!board->isEmpty(Square(i, j)))
				{
					return ResponseCodes::ILLIGAL;
				}
			}
		}
		else if (src.second > dst.second)
		{
			for (i = src.first + 1, j = src.second - 1; i < dst.first && j > dst.second; i++, j--)
			{
				if (!board->isEmpty(Square(i, j)))
				{
					return ResponseCodes::ILLIGAL;
				}
			}
		}
	}
	else if (src.first > dst.first)
	{
		if (src.second < dst.second)
		{
			for (i = src.first - 1, j = src.second + 1; i > dst.first && j < dst.second; i--, j++)
			{
				if (!board->isEmpty(Square(i, j)))
				{
					return ResponseCodes::ILLIGAL;
				}
			}
		}
		else if (src.second > dst.second)
		{
			for (i = src.first - 1, j = src.second - 1; i > dst.first && j > dst.second; i--, j--)
			{
				if (!board->isEmpty(Square(i, j)))
				{
					return ResponseCodes::ILLIGAL;
				}
			}
		}
	}

	return ResponseCodes::SUCCESS;
}