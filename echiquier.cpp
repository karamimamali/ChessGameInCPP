#include "echiquier.h"
#include <iostream>
#include <string>
#include <cmath>
#include <cassert>

// ---------------------------------------------------------------------------
// Constructor / Destructor
// ---------------------------------------------------------------------------

Echiquier::Echiquier() : en_passant_target_() {
    alloc_mem_echiquier();

    // White pieces (row 0 = rank 1)
    pieces[Blanc] = {
        new Tour    (Blanc, "\u2656",  0, Square(0, 0)),
        new Cavalier(Blanc, "\u2658",  1, Square(0, 1)),
        new Fou     (Blanc, "\u2657",  2, Square(0, 2)),
        new Dame    (Blanc, "\u2655",  3, Square(0, 3)),
        new Roi     (Blanc, "\u2654",  4, Square(0, 4)),
        new Fou     (Blanc, "\u2657",  5, Square(0, 5)),
        new Cavalier(Blanc, "\u2658",  6, Square(0, 6)),
        new Tour    (Blanc, "\u2656",  7, Square(0, 7))
    };
    // Black pieces (row 7 = rank 8)
    pieces[Noir] = {
        new Tour    (Noir, "\u265C",  8, Square(7, 0)),
        new Cavalier(Noir, "\u265E",  9, Square(7, 1)),
        new Fou     (Noir, "\u265D", 10, Square(7, 2)),
        new Dame    (Noir, "\u265B", 11, Square(7, 3)),
        new Roi     (Noir, "\u265A", 12, Square(7, 4)),
        new Fou     (Noir, "\u265D", 13, Square(7, 5)),
        new Cavalier(Noir, "\u265E", 14, Square(7, 6)),
        new Tour    (Noir, "\u265C", 15, Square(7, 7))
    };

    // Pawns
    for (int i = 0; i < 8; i++) {
        pieces[Blanc].push_back(new Pion(Blanc, "\u2659" + std::string(1, (char)i), 16 + i, Square(1, i)));
        pieces[Noir].push_back( new Pion(Noir,  "\u265F" + std::string(1, (char)i), 24 + i, Square(6, i)));
    }

    // Place all pieces on the board
    for (auto p : pieces[Blanc]) pose_piece(p, p->get_pos());
    for (auto p : pieces[Noir])  pose_piece(p, p->get_pos());
}

Echiquier::~Echiquier() {
    for (int c = 0; c < 2; c++)
        for (auto p : pieces[c])
            delete p;
}

void Echiquier::alloc_mem_echiquier() {
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            echiquier_[r][c] = nullptr;
}

// ---------------------------------------------------------------------------
// Board access
// ---------------------------------------------------------------------------

void Echiquier::pose_piece(Piece* p, const Square& s) {
    echiquier_[s.get_row()][s.get_col()] = p;
}

void Echiquier::remove_piece(const Square& s) {
    echiquier_[s.get_row()][s.get_col()] = nullptr;
}

Piece* Echiquier::get_piece(const Square& s) const {
    return echiquier_[s.get_row()][s.get_col()];
}

bool Echiquier::est_case_vide(const Square& s) const {
    return get_piece(s) == nullptr;
}

// ---------------------------------------------------------------------------
// Display
// ---------------------------------------------------------------------------

void Echiquier::affiche() const {
    const std::string space5(5, ' ');
    std::cout << "\n     a     b     c     d     e     f     g     h    \n";
    std::cout <<   "  +-----+-----+-----+-----+-----+-----+-----+-----+\n";
    for (int i = 7; i >= 0; i--) {
        std::cout << i + 1 << " ";
        for (int j = 0; j < 8; j++) {
            std::cout << "|";
            if (echiquier_[i][j]) {
                std::cout << "\u0020\u0020";
                echiquier_[i][j]->affiche();
                std::cout << "\u0020 ";
            } else {
                std::cout << space5;
            }
        }
        std::cout << "|\n  +-----+-----+-----+-----+-----+-----+-----+-----+\n";
    }
}

// ---------------------------------------------------------------------------
// Path checking (sliding pieces)
// ---------------------------------------------------------------------------

bool Echiquier::path_is_clear(const Square& from, const Square& to) const {
    Piece* p = get_piece(from);
    if (!p) return true;
    auto squares = p->path(from, to);
    for (auto& sq : squares)
        if (!est_case_vide(sq)) return false;
    return true;
}

// ---------------------------------------------------------------------------
// Attack detection
// ---------------------------------------------------------------------------

bool Echiquier::is_square_attacked(const Square& s, couleur_t attacker_color) const {
    for (auto p : pieces[attacker_color]) {
        if (!p->get_pos().is_valid()) continue;
        // Check the piece still exists on the board (not captured)
        if (get_piece(p->get_pos()) != p) continue;

        const Square& from = p->get_pos();
        if (p->is_pawn()) {
            // Pawns attack diagonally
            auto pion = static_cast<Pion*>(p);
            if (pion->is_capture_move(from, s)) return true;
        } else {
            if (p->is_legal_move(from, s) && path_is_clear(from, s))
                return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------
// King location
// ---------------------------------------------------------------------------

Square Echiquier::find_king(couleur_t color) const {
    for (auto p : pieces[color]) {
        if (p->is_king() && get_piece(p->get_pos()) == p)
            return p->get_pos();
    }
    return Square(); // invalid (should never happen in a valid game)
}

// ---------------------------------------------------------------------------
// Check detection
// ---------------------------------------------------------------------------

bool Echiquier::is_in_check(couleur_t color) const {
    Square king_pos = find_king(color);
    if (!king_pos.is_valid()) return false;
    couleur_t opp = (color == Blanc) ? Noir : Blanc;
    return is_square_attacked(king_pos, opp);
}

// ---------------------------------------------------------------------------
// Simulate move and test check
// ---------------------------------------------------------------------------

bool Echiquier::move_leaves_king_in_check(const Square& from, const Square& to, couleur_t color) const {
    // Temporarily apply the move on a copy of the board state
    Piece* moving   = get_piece(from);
    Piece* captured = get_piece(to);

    // Temporarily mutate (we'll undo after)
    const_cast<Echiquier*>(this)->echiquier_[to.get_row()][to.get_col()]     = moving;
    const_cast<Echiquier*>(this)->echiquier_[from.get_row()][from.get_col()] = nullptr;
    Square old_pos = moving->get_pos();
    const_cast<Piece*>(moving)->set_pos(to);

    bool in_check = is_in_check(color);

    // Undo
    const_cast<Echiquier*>(this)->echiquier_[from.get_row()][from.get_col()] = moving;
    const_cast<Echiquier*>(this)->echiquier_[to.get_row()][to.get_col()]     = captured;
    const_cast<Piece*>(moving)->set_pos(old_pos);

    return in_check;
}

// ---------------------------------------------------------------------------
// Move execution
// ---------------------------------------------------------------------------

bool Echiquier::deplace(const Square& from, const Square& to, couleur_t color, char promote) {
    // --- Basic validation ---
    if (!from.is_valid() || !to.is_valid()) {
        std::cout << "-> Invalid square coordinates.\n";
        return false;
    }
    Piece* p = get_piece(from);
    if (!p) {
        std::cout << "-> No piece on " << from.to_string() << ".\n";
        return false;
    }
    if (p->get_color() != color) {
        std::cout << "-> That piece does not belong to you.\n";
        return false;
    }

    Piece* dest_piece = get_piece(to);
    // Friendly fire check
    if (dest_piece && dest_piece->get_color() == color) {
        std::cout << "-> Cannot capture your own piece.\n";
        return false;
    }

    bool is_capture = (dest_piece != nullptr);
    bool en_passant = false;

    // --- Pawn-specific logic ---
    if (p->is_pawn()) {
        Pion* pawn = static_cast<Pion*>(p);

        if (pawn->is_advance_move(from, to)) {
            // Must not capture on advance
            if (!est_case_vide(to)) {
                std::cout << "-> Pawn cannot advance onto an occupied square.\n";
                return false;
            }
            // Two-square advance: middle square must be empty
            if (pawn->is_double_advance(from, to)) {
                int mid_row = (from.get_row() + to.get_row()) / 2;
                Square mid(mid_row, from.get_col());
                if (!est_case_vide(mid)) {
                    std::cout << "-> Pawn path is blocked.\n";
                    return false;
                }
            }
        } else if (pawn->is_capture_move(from, to)) {
            // Check normal capture
            if (dest_piece && dest_piece->get_color() != color) {
                is_capture = true;
            } else if (en_passant_target_.is_valid() && to == en_passant_target_) {
                // En passant capture
                en_passant = true;
            } else {
                std::cout << "-> Pawn can only move diagonally to capture.\n";
                return false;
            }
        } else {
            std::cout << "-> Illegal pawn move.\n";
            return false;
        }
    } else {
        // Non-pawn: check geometric legality
        if (!p->is_legal_move(from, to)) {
            std::cout << "-> Illegal move for this piece.\n";
            return false;
        }
        // Check path for sliding pieces
        if (!path_is_clear(from, to)) {
            std::cout << "-> Path is blocked.\n";
            return false;
        }
    }

    // --- Check: move must not leave own king in check ---
    // For en passant, handle separately
    if (en_passant) {
        int captured_row = from.get_row();
        Square captured_sq(captured_row, to.get_col());
        Piece* ep_captured = get_piece(captured_sq);

        // Simulate
        echiquier_[to.get_row()][to.get_col()]         = p;
        echiquier_[from.get_row()][from.get_col()]     = nullptr;
        echiquier_[captured_row][to.get_col()]         = nullptr;
        p->set_pos(to);

        bool in_check = is_in_check(color);

        // Undo
        echiquier_[from.get_row()][from.get_col()]     = p;
        echiquier_[to.get_row()][to.get_col()]         = nullptr;
        echiquier_[captured_row][to.get_col()]         = ep_captured;
        p->set_pos(from);

        if (in_check) {
            std::cout << "-> Move leaves your king in check.\n";
            return false;
        }

        // Execute en passant
        echiquier_[to.get_row()][to.get_col()]     = p;
        echiquier_[from.get_row()][from.get_col()] = nullptr;
        echiquier_[captured_row][to.get_col()]     = nullptr;
        p->set_pos(to);
        p->mark_moved();

        // Mark ep_captured as off-board
        if (ep_captured) ep_captured->set_pos(Square(-1, -1));

        std::cout << "-> En passant capture: " << p->to_string() << " " << from.to_string() << to.to_string() << "\n";
        en_passant_target_ = Square(); // reset
    } else {
        if (move_leaves_king_in_check(from, to, color)) {
            std::cout << "-> Move leaves your king in check.\n";
            return false;
        }

        // Print move description
        std::cout << "-> " << (is_capture ? "capture" : "move") << " of "
                  << p->to_string() << " " << from.to_string() << to.to_string() << "\n";

        // Execute move
        if (dest_piece) dest_piece->set_pos(Square(-1, -1)); // mark as captured
        echiquier_[to.get_row()][to.get_col()]     = p;
        echiquier_[from.get_row()][from.get_col()] = nullptr;
        p->set_pos(to);
        p->mark_moved();

        // Update en passant target
        if (p->is_pawn() && static_cast<Pion*>(p)->is_double_advance(from, to)) {
            int ep_row = (from.get_row() + to.get_row()) / 2;
            en_passant_target_ = Square(ep_row, from.get_col());
        } else {
            en_passant_target_ = Square(); // reset
        }
    }

    // --- Pawn promotion ---
    if (p->is_pawn()) {
        int promo_row = (color == Blanc) ? 7 : 0;
        if (to.get_row() == promo_row) {
            char choice = promote;
            // Prompt if no valid pre-supplied choice (allows automated testing with default 'Q')
            if (choice != 'Q' && choice != 'R' && choice != 'B' && choice != 'N') {
                std::cout << "Promote pawn to (Q/R/B/N)? ";
                if (!(std::cin >> choice)) choice = 'Q'; // default on EOF
            }

            // Remove pawn
            echiquier_[to.get_row()][to.get_col()] = nullptr;
            Piece* new_piece = nullptr;
            if (choice == 'R')
                new_piece = new Tour    (color, (color == Blanc ? "\u2656" : "\u265C"), -1, to);
            else if (choice == 'B')
                new_piece = new Fou     (color, (color == Blanc ? "\u2657" : "\u265D"), -1, to);
            else if (choice == 'N')
                new_piece = new Cavalier(color, (color == Blanc ? "\u2658" : "\u265E"), -1, to);
            else // default Q
                new_piece = new Dame    (color, (color == Blanc ? "\u2655" : "\u265B"), -1, to);

            new_piece->mark_moved();
            echiquier_[to.get_row()][to.get_col()] = new_piece;
            pieces[color].push_back(new_piece);
            std::cout << "-> Pawn promoted to " << new_piece->to_string() << "\n";
        }
    }

    return true;
}

// ---------------------------------------------------------------------------
// Castling
// ---------------------------------------------------------------------------

bool Echiquier::castle_kingside(couleur_t color) {
    int row = (color == Blanc) ? 0 : 7;
    Square king_sq(row, 4);
    Square rook_sq(row, 7);

    Piece* king = get_piece(king_sq);
    Piece* rook = get_piece(rook_sq);

    if (!king || !king->is_king() || king->has_moved()) {
        std::cout << "-> Castling not allowed: king has moved or is not in place.\n";
        return false;
    }
    if (!rook || !rook->is_rook() || rook->has_moved()) {
        std::cout << "-> Castling not allowed: rook has moved or is not in place.\n";
        return false;
    }
    // Squares between king and rook must be empty
    for (int c = 5; c <= 6; c++) {
        if (!est_case_vide(Square(row, c))) {
            std::cout << "-> Castling path is blocked.\n";
            return false;
        }
    }
    // King must not be in check, and must not pass through attacked squares
    couleur_t opp = (color == Blanc) ? Noir : Blanc;
    if (is_in_check(color)) {
        std::cout << "-> Cannot castle while in check.\n";
        return false;
    }
    for (int c = 4; c <= 6; c++) {
        if (is_square_attacked(Square(row, c), opp)) {
            std::cout << "-> Castling squares are under attack.\n";
            return false;
        }
    }

    // Execute castling: king to g-file (col 6), rook to f-file (col 5)
    echiquier_[row][6] = king; king->set_pos(Square(row, 6)); king->mark_moved();
    echiquier_[row][5] = rook; rook->set_pos(Square(row, 5)); rook->mark_moved();
    echiquier_[row][4] = nullptr;
    echiquier_[row][7] = nullptr;

    std::cout << "-> Kingside castling (O-O)\n";
    en_passant_target_ = Square();
    return true;
}

bool Echiquier::castle_queenside(couleur_t color) {
    int row = (color == Blanc) ? 0 : 7;
    Square king_sq(row, 4);
    Square rook_sq(row, 0);

    Piece* king = get_piece(king_sq);
    Piece* rook = get_piece(rook_sq);

    if (!king || !king->is_king() || king->has_moved()) {
        std::cout << "-> Castling not allowed: king has moved or is not in place.\n";
        return false;
    }
    if (!rook || !rook->is_rook() || rook->has_moved()) {
        std::cout << "-> Castling not allowed: rook has moved or is not in place.\n";
        return false;
    }
    for (int c = 1; c <= 3; c++) {
        if (!est_case_vide(Square(row, c))) {
            std::cout << "-> Castling path is blocked.\n";
            return false;
        }
    }
    couleur_t opp = (color == Blanc) ? Noir : Blanc;
    if (is_in_check(color)) {
        std::cout << "-> Cannot castle while in check.\n";
        return false;
    }
    // King passes through d-file (col 3) and lands on c-file (col 2)
    for (int c = 2; c <= 4; c++) {
        if (is_square_attacked(Square(row, c), opp)) {
            std::cout << "-> Castling squares are under attack.\n";
            return false;
        }
    }

    echiquier_[row][2] = king; king->set_pos(Square(row, 2)); king->mark_moved();
    echiquier_[row][3] = rook; rook->set_pos(Square(row, 3)); rook->mark_moved();
    echiquier_[row][4] = nullptr;
    echiquier_[row][0] = nullptr;

    std::cout << "-> Queenside castling (O-O-O)\n";
    en_passant_target_ = Square();
    return true;
}

// ---------------------------------------------------------------------------
// Checkmate / Stalemate
// ---------------------------------------------------------------------------

bool Echiquier::has_no_legal_moves(couleur_t color) const {
    // Try every piece and every possible destination
    for (auto p : pieces[color]) {
        if (get_piece(p->get_pos()) != p) continue; // captured

        const Square& from = p->get_pos();

        for (int r = 0; r < 8; r++) {
            for (int c = 0; c < 8; c++) {
                Square to(r, c);
                Piece* dest = get_piece(to);

                // Can't capture own piece
                if (dest && dest->get_color() == color) continue;

                if (p->is_pawn()) {
                    Pion* pawn = static_cast<Pion*>(p);
                    bool adv = pawn->is_advance_move(from, to);
                    bool cap = pawn->is_capture_move(from, to);
                    if (!adv && !cap) continue;
                    if (adv && !est_case_vide(to)) continue;
                    if (adv && pawn->is_double_advance(from, to)) {
                        int mid_row = (from.get_row() + to.get_row()) / 2;
                        if (!est_case_vide(Square(mid_row, from.get_col()))) continue;
                    }
                    if (cap && !dest && !(en_passant_target_.is_valid() && to == en_passant_target_)) continue;
                } else {
                    if (!p->is_legal_move(from, to)) continue;
                    if (!path_is_clear(from, to)) continue;
                }

                if (!const_cast<Echiquier*>(this)->move_leaves_king_in_check(from, to, color))
                    return false;
            }
        }
    }
    return true;
}

bool Echiquier::is_checkmate(couleur_t color) const {
    return is_in_check(color) && has_no_legal_moves(color);
}

bool Echiquier::is_stalemate(couleur_t color) const {
    return !is_in_check(color) && has_no_legal_moves(color);
}

// ---------------------------------------------------------------------------
// Canonical position
// ---------------------------------------------------------------------------

std::string Echiquier::pgn_piece_name(const std::string& name, bool view_pawn, bool view_color) const {
    std::string psymb;
    if      (name == "\u2656") psymb = "R";
    else if (name == "\u2658") psymb = "N";
    else if (name == "\u2657") psymb = "B";
    else if (name == "\u2655") psymb = "Q";
    else if (name == "\u2654") psymb = "K";
    else if (name.rfind("\u2659", 0) == 0 && view_pawn) psymb = "P";

    if (!psymb.empty()) {
        return view_color ? "w" + psymb : psymb;
    }

    if      (name == "\u265C") psymb = "R";
    else if (name == "\u265E") psymb = "N";
    else if (name == "\u265D") psymb = "B";
    else if (name == "\u265B") psymb = "Q";
    else if (name == "\u265A") psymb = "K";
    else if (name.rfind("\u265F", 0) == 0 && view_pawn) psymb = "P";

    if (!psymb.empty()) {
        return view_color ? "b" + psymb : psymb;
    }
    return "";
}

std::string Echiquier::canonical_position() const {
    std::string output;
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            Square sq(row, col);
            if (!est_case_vide(sq))
                output += pgn_piece_name(get_piece(sq)->to_string(), true, true);
            output += ",";
        }
    }
    return output;
}
