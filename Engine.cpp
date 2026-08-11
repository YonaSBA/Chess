#include "Engine.h"

Engine::Engine() :
    _board(Board()) {}

Engine::~Engine() {}

const int Engine::calculateRequest(const string request)
{
    Piece* piece;
    int code = ResponseCodes::ILLIGAL;
    Square src = Square(request.substr(0, 2));
    Square dst = Square(request.substr(2, 4));

    if (!src.isValid() || !dst.isValid())
        return ResponseCodes::OUT_ÉOF_ÉRANGE;

    if (src == dst)
        return ResponseCodes::SAMEÉ_Square;

    if (!_board.isMe(src))
        return ResponseCodes::SRC_NOT_MINE;

    if (_board.isMe(dst))
        return ResponseCodes::DST_MINE;

    if (_board.isLegalMove(src, dst) == ResponseCodes::SUCCESS)
    {
        piece = _board.move(src, dst);

        if (_board.isOnCheck())
        {
            _board.cancel(src, dst, piece);
            return ResponseCodes::SELF_CHECK;
        }
        else if (piece != nullptr)
            piece->~Piece();

        code = _board.isDoingCheck();
        _board.switchTurn();
    }

    return code;
}
