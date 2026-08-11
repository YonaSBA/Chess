#pragma once

#include <map>

#include "Piece.h"

using std::map;
using std::swap;

class Piece;

class Board
{
public:
	Board();
	~Board();

	const bool isBlack(const Square Square) const;
	const bool isWhite(const Square Square) const;

	const bool isMe(const Square Square) const;
	const bool isEmpty(const Square Square) const;
	const bool isOpponent(const Square Square) const;
	const bool isOpponent(const Square me, const Square other) const;

	const int isLegalMove(const Square src, const Square dst) const;

	void switchTurn();

	Piece* move(const Square src, const Square dst);
	void cancel(Square src, Square dest, Piece* p);

	const bool isOnCheck() const;
	const int isDoingCheck() const;

private:
	string _turn;
	Square _blackKing;
	Square _whiteKing;
	map<Square, Piece*> _whitePieces;
	map<Square, Piece*> _blackPieces;
};
