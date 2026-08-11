#include "Square.h"

Square::Square(const string Square) :
	pair<int, int>(Square[0] - 96, Square[1] - 48) {}

Square::Square(const int column, const int row) :
	pair<int, int>(column, row) {}

Square::~Square() {}

bool Square::isValid() const
{
	return first > 0 && first <= LEN && second > 0 && second <= LEN;
}

bool operator==(const Square& me, const Square& other)
{
	return me.first == other.first && me.second == other.second;
}