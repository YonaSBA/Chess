#include "Board.h"

#include "King.h"
#include "Rook.h"
#include "Pawn.h"
#include "Queen.h"
#include "Knight.h"

Board::Board() : _turn("black"), _blackKing(Square("e8")), _whiteKing(Square("e1"))
{
    _whitePieces[Square("a1")] = new Rook();
    _whitePieces[Square("b1")] = new Knight();
    _whitePieces[Square("c1")] = new Bishop();
    _whitePieces[Square("d1")] = new Queen();
    _whitePieces[Square("e1")] = new King();
    _whitePieces[Square("f1")] = new Bishop();
    _whitePieces[Square("g1")] = new Knight();
    _whitePieces[Square("h1")] = new Rook();

    _whitePieces[Square("a2")] = new Pawn("white");
    _whitePieces[Square("b2")] = new Pawn("white");
    _whitePieces[Square("c2")] = new Pawn("white");
    _whitePieces[Square("d2")] = new Pawn("white");
    _whitePieces[Square("e2")] = new Pawn("white");
    _whitePieces[Square("f2")] = new Pawn("white");
    _whitePieces[Square("g2")] = new Pawn("white");
    _whitePieces[Square("h2")] = new Pawn("white");

    _blackPieces[Square("a7")] = new Pawn("black");
    _blackPieces[Square("b7")] = new Pawn("black");
    _blackPieces[Square("c7")] = new Pawn("black");
    _blackPieces[Square("d7")] = new Pawn("black");
    _blackPieces[Square("e7")] = new Pawn("black");
    _blackPieces[Square("f7")] = new Pawn("black");
    _blackPieces[Square("g7")] = new Pawn("black");
    _blackPieces[Square("h7")] = new Pawn("black");

    _blackPieces[Square("a8")] = new Rook();
    _blackPieces[Square("b8")] = new Knight();
    _blackPieces[Square("c8")] = new Bishop();
    _blackPieces[Square("d8")] = new Queen();
    _blackPieces[Square("e8")] = new King();
    _blackPieces[Square("f8")] = new Bishop();
    _blackPieces[Square("g8")] = new Knight();
    _blackPieces[Square("h8")] = new Rook();
}
    
Board::~Board() {}

const bool Board::isBlack(const Square Square) const
{
    return _blackPieces.find(Square) != _blackPieces.end();
}

const bool Board::isWhite(const Square Square) const
{
    return _whitePieces.find(Square) != _whitePieces.end();
}

const bool Board::isMe(const Square Square) const
{
    return _turn == "black" ? isBlack(Square) : isWhite(Square);
}

const bool Board::isEmpty(const Square Square) const
{
    return !isBlack(Square) && !isWhite(Square);
}

const bool Board::isOpponent(const Square Square) const
{
    return _turn == "black" ? isWhite(Square) : isBlack(Square);
}

const bool Board::isOpponent(const Square me, const Square other) const
{
    return isBlack(me) && isWhite(other) || isWhite(me) && isBlack(other);
}

const int Board::isLegalMove(const Square src, const Square dst) const
{
    return isBlack(src) ? _blackPieces.at(src)->isLegalMove(this, src, dst) : _whitePieces.at(src)->isLegalMove(this, src, dst);
}

void Board::switchTurn() 
{
    _turn = _turn == "black" ? "white" : "black";
}

Piece* Board::move(const Square src, const Square dst)
{
    Piece* piece = nullptr;

    if (isBlack(src))
    {
        if (isWhite(dst))
        {
            piece = _whitePieces[dst];
            _whitePieces.erase(dst);
        }

        _blackPieces[dst] = _blackPieces[src];
        _blackPieces.erase(src);
        
        if (src == _blackKing)
        {
            _blackKing = dst;
        }
    }
    else
    {
        if (isBlack(dst))
        {
            piece = _blackPieces[dst];
            _blackPieces.erase(dst);
        }

        _whitePieces[dst] = _whitePieces[src];
        _whitePieces.erase(src);

        if (src == _whiteKing)
        {
            _whiteKing = dst;
        }
    }
    
    return piece;
}

void Board::cancel(Square src, Square dst, Piece* piece)
{
    if (isBlack(dst))
    {
        _blackPieces[src] = _blackPieces[dst];
        _blackPieces.erase(dst);

        if (piece != nullptr)
        {
            _whitePieces[dst] = piece;
        }

        if (dst == _blackKing)
        {
            _blackKing = src;
        }
    }
    else
    {
        _whitePieces[src] = _whitePieces[dst];
        _blackPieces[dst] = piece;

        if (piece != nullptr)
        {
            _blackPieces[dst] = piece;
        }

        if (dst == _whiteKing)
        {
            _whiteKing = src;
        }
    }
}

const bool Board::isOnCheck() const
{
    if (_turn == "black")
    {
        for (map<Square, Piece*>::const_iterator it = _whitePieces.begin(); it != _whitePieces.end(); it++)
        {
            if (it->second->isLegalMove(this, it->first, _blackKing) == ResponseCodes::SUCCESS)
            {
                return true;
            }
        }
    }
    else
    {
        for (map<Square, Piece*>::const_iterator it = _blackPieces.begin(); it != _blackPieces.end(); it++)
        {
            if (it->second->isLegalMove(this, it->first, _whiteKing) == ResponseCodes::SUCCESS)
            {
                return true;
            }
        }
    }

    return false;
}

const int Board::isDoingCheck() const
{
    int checks = 0;
    Square king = _turn == "black" ? _whiteKing : _blackKing;
    map<Square, bool> nearby = { {Square(king.first + 1, king.second), false },
                                 {Square(king.first - 1, king.second), false },
                                 {Square(king.first, king.second + 1), false },
                                 {Square(king.first, king.second - 1), false },
                                 {Square(king.first + 1, king.second + 1), false },
                                 {Square(king.first + 1, king.second - 1), false },
                                 {Square(king.first - 1, king.second + 1), false },
                                 {Square(king.first - 1, king.second - 1), false } };

    for (map<Square, bool>::iterator it = nearby.begin(); it != nearby.end();)
    {
        !it->first.isValid() || isBlack(it->first) ? nearby.erase(it++) : ++it;
    }

    nearby.insert({ king, false });

    if (_turn == "black")
    {
        for (map<Square, Piece*>::const_iterator i = _blackPieces.begin(); i != _blackPieces.end(); i++)
        {
            for (map<Square, bool>::iterator j = nearby.begin(); j != nearby.end(); ++j)
            {
                if (i->second->isLegalMove(this, i->first, j->first) == ResponseCodes::SUCCESS)
                {
                    nearby[j->first] = true;
                }
            }
        }
    }
    else
    {
        for (map<Square, Piece*>::const_iterator i = _whitePieces.begin(); i != _whitePieces.end(); i++)
        {
            for (map<Square, bool>::iterator j = nearby.begin(); j != nearby.end(); ++j)
            {
                if (i->second->isLegalMove(this, i->first, j->first) == ResponseCodes::SUCCESS)
                {
                    nearby[j->first] = true;
                }
            }
        }
    }

    for (map<Square, bool>::iterator it = nearby.begin(); it != nearby.end(); ++it)
    {
        if (nearby[it->first])
        {
            checks++;
        }
    }

    if (checks == nearby.size())
        return ResponseCodes::CHECKMATE;

    if (nearby.at(king))
        return ResponseCodes::CHECK;
    
    return ResponseCodes::SUCCESS;
}
