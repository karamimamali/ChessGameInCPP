#include "piece.h"
#include <iostream>
#include <cmath>

// ---------------------------------------------------------------------------
// Piece base
// ---------------------------------------------------------------------------

Piece::Piece(couleur_t color, const std::string& name, int id, const Square& pos)
    : color_(color), name_(name), id_(id), pos_(pos), has_moved_(false) {}

void Piece::affiche() const {
    std::cout << name_;
}

// Default path: no intermediate squares (for non-sliding pieces like Knight, King).
std::vector<Square> Piece::path(const Square& /*from*/, const Square& /*to*/) const {
    return {};
}

// ---------------------------------------------------------------------------
// Tour (Rook)
// ---------------------------------------------------------------------------

bool Tour::is_legal_move(const Square& from, const Square& to) const {
    return (from.get_row() == to.get_row() || from.get_col() == to.get_col())
        && !(from == to);
}

std::vector<Square> Tour::path(const Square& from, const Square& to) const {
    std::vector<Square> squares;
    int dr = 0, dc = 0;
    if (to.get_row() > from.get_row()) dr = 1;
    else if (to.get_row() < from.get_row()) dr = -1;
    if (to.get_col() > from.get_col()) dc = 1;
    else if (to.get_col() < from.get_col()) dc = -1;

    int r = from.get_row() + dr, c = from.get_col() + dc;
    while (r != to.get_row() || c != to.get_col()) {
        squares.emplace_back(r, c);
        r += dr;
        c += dc;
    }
    return squares;
}

// ---------------------------------------------------------------------------
// Cavalier (Knight)
// ---------------------------------------------------------------------------

bool Cavalier::is_legal_move(const Square& from, const Square& to) const {
    int dr = std::abs(to.get_row() - from.get_row());
    int dc = std::abs(to.get_col() - from.get_col());
    return (dr == 2 && dc == 1) || (dr == 1 && dc == 2);
}

// ---------------------------------------------------------------------------
// Fou (Bishop)
// ---------------------------------------------------------------------------

bool Fou::is_legal_move(const Square& from, const Square& to) const {
    int dr = std::abs(to.get_row() - from.get_row());
    int dc = std::abs(to.get_col() - from.get_col());
    return dr == dc && dr != 0;
}

std::vector<Square> Fou::path(const Square& from, const Square& to) const {
    std::vector<Square> squares;
    int dr = (to.get_row() > from.get_row()) ? 1 : -1;
    int dc = (to.get_col() > from.get_col()) ? 1 : -1;
    int r = from.get_row() + dr, c = from.get_col() + dc;
    while (r != to.get_row() || c != to.get_col()) {
        squares.emplace_back(r, c);
        r += dr;
        c += dc;
    }
    return squares;
}

// ---------------------------------------------------------------------------
// Dame (Queen)
// ---------------------------------------------------------------------------

bool Dame::is_legal_move(const Square& from, const Square& to) const {
    int dr = std::abs(to.get_row() - from.get_row());
    int dc = std::abs(to.get_col() - from.get_col());
    bool rook_move   = (dr == 0 || dc == 0) && !(from == to);
    bool bishop_move = (dr == dc && dr != 0);
    return rook_move || bishop_move;
}

std::vector<Square> Dame::path(const Square& from, const Square& to) const {
    std::vector<Square> squares;
    int dr = 0, dc = 0;
    if (to.get_row() > from.get_row()) dr = 1;
    else if (to.get_row() < from.get_row()) dr = -1;
    if (to.get_col() > from.get_col()) dc = 1;
    else if (to.get_col() < from.get_col()) dc = -1;

    int r = from.get_row() + dr, c = from.get_col() + dc;
    while (r != to.get_row() || c != to.get_col()) {
        squares.emplace_back(r, c);
        r += dr;
        c += dc;
    }
    return squares;
}

// ---------------------------------------------------------------------------
// Roi (King)
// ---------------------------------------------------------------------------

bool Roi::is_legal_move(const Square& from, const Square& to) const {
    int dr = std::abs(to.get_row() - from.get_row());
    int dc = std::abs(to.get_col() - from.get_col());
    return dr <= 1 && dc <= 1 && !(from == to);
}

// ---------------------------------------------------------------------------
// Pion (Pawn)
// ---------------------------------------------------------------------------

bool Pion::is_advance_move(const Square& from, const Square& to) const {
    int dir = (color_ == Blanc) ? 1 : -1;
    int dr = to.get_row() - from.get_row();
    int dc = to.get_col() - from.get_col();
    if (dc != 0) return false;
    if (dr == dir) return true;
    // Double advance from starting row
    int start_row = (color_ == Blanc) ? 1 : 6;
    if (dr == 2 * dir && from.get_row() == start_row) return true;
    return false;
}

bool Pion::is_capture_move(const Square& from, const Square& to) const {
    int dir = (color_ == Blanc) ? 1 : -1;
    int dr = to.get_row() - from.get_row();
    int dc = std::abs(to.get_col() - from.get_col());
    return dr == dir && dc == 1;
}

bool Pion::is_double_advance(const Square& from, const Square& to) const {
    int dir = (color_ == Blanc) ? 1 : -1;
    int start_row = (color_ == Blanc) ? 1 : 6;
    return to.get_col() == from.get_col()
        && to.get_row() - from.get_row() == 2 * dir
        && from.get_row() == start_row;
}

bool Pion::is_legal_move(const Square& from, const Square& to) const {
    return is_advance_move(from, to) || is_capture_move(from, to);
}
