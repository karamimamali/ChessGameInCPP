#pragma once
#include "piece.h"
#include <string>
#include <vector>
#include <optional>

/**
 * @brief Represents the chessboard and all pieces on it.
 *
 * Manages:
 *  - Piece storage (8x8 grid of Piece pointers)
 *  - Move execution (standard, castling, en passant, promotion)
 *  - Move legality validation (geometry, obstacles, check detection)
 *  - Check, checkmate, and stalemate detection
 */
class Echiquier {
public:
    Echiquier();
    ~Echiquier();

    // Non-copyable (owns heap-allocated pieces)
    Echiquier(const Echiquier&) = delete;
    Echiquier& operator=(const Echiquier&) = delete;

    /// Display the board to stdout.
    void affiche() const;

    /// Get the piece on a given square (nullptr if empty).
    Piece* get_piece(const Square& s) const;

    /// Returns true if the square is empty.
    bool est_case_vide(const Square& s) const;

    /**
     * @brief Attempt to move a piece from `from` to `to` for player `color`.
     *
     * Validates:
     *  - Square bounds
     *  - Piece exists at origin with correct color
     *  - Geometric legality (via piece's is_legal_move)
     *  - No friendly fire
     *  - No jumping over pieces (sliding pieces)
     *  - Pawn special rules (advance vs. capture)
     *  - King not left in check after move
     *
     * @param from    Origin square.
     * @param to      Destination square.
     * @param color   Color of the player making the move.
     * @param promote Promotion choice character ('Q','R','B','N'); used only for pawn promotion.
     * @return true on success, false if the move is illegal (with error message printed).
     */
    bool deplace(const Square& from, const Square& to, couleur_t color, char promote = 'Q');

    /**
     * @brief Perform kingside castling (O-O) for the given color.
     * @return true on success.
     */
    bool castle_kingside(couleur_t color);

    /**
     * @brief Perform queenside castling (O-O-O) for the given color.
     * @return true on success.
     */
    bool castle_queenside(couleur_t color);

    /// Returns true if the king of `color` is currently in check.
    bool is_in_check(couleur_t color) const;

    /// Returns true if the player `color` has no legal moves (stalemate or checkmate).
    bool has_no_legal_moves(couleur_t color) const;

    /// Returns true if `color` is in checkmate.
    bool is_checkmate(couleur_t color) const;

    /// Returns true if `color` is in stalemate.
    bool is_stalemate(couleur_t color) const;

    /// Returns the canonical position string (a1..h8 order).
    std::string canonical_position() const;

    /// En passant target square (the square behind a pawn that just double-advanced), or invalid.
    Square en_passant_target_;

    /// Place a piece on the board (used during initialization and promotion).
    void pose_piece(Piece* p, const Square& s);

    /// Lists of pieces per color (index 0 = Blanc, 1 = Noir).
    std::vector<Piece*> pieces[2];

private:
    /// 8x8 array of piece pointers; nullptr means empty square.
    Piece* echiquier_[8][8];

    /// Allocate and clear the board array.
    void alloc_mem_echiquier();

    /// Remove a piece from the board (does NOT delete — captured pieces stay allocated until game end).
    void remove_piece(const Square& s);

    /// Returns true if the square is attacked by any piece of `attacker_color`.
    bool is_square_attacked(const Square& s, couleur_t attacker_color) const;

    /**
     * @brief Simulate a move and test whether `color`'s king is in check afterwards.
     *        Used to validate that a move does not leave one's own king in check.
     */
    bool move_leaves_king_in_check(const Square& from, const Square& to, couleur_t color) const;

    /// Returns the pgn letter string (with optional color prefix and pawn 'P').
    std::string pgn_piece_name(const std::string& name, bool view_pawn, bool view_color) const;

    /// Find the king of `color` on the board.
    Square find_king(couleur_t color) const;

    /// Check if a path between two squares is clear (no pieces blocking).
    bool path_is_clear(const Square& from, const Square& to) const;
};
