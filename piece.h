#pragma once
#include "square.h"
#include <string>
#include <vector>

/// Color enumeration for pieces.
typedef enum { Blanc = 0, Noir = 1 } couleur_t;

/**
 * @brief Abstract base class for all chess pieces.
 *
 * Each concrete subclass implements is_legal_move() according to piece-specific movement rules.
 */
class Piece {
public:
    /**
     * @param color  Color of the piece (Blanc or Noir).
     * @param name   UTF-8 symbol string used for display.
     * @param id     Unique piece identifier.
     * @param pos    Initial position on the board.
     */
    Piece(couleur_t color, const std::string& name, int id, const Square& pos);

    virtual ~Piece() = default;

    couleur_t get_color() const { return color_; }
    const std::string& to_string() const { return name_; }
    int get_id() const { return id_; }
    Square get_pos() const { return pos_; }
    void set_pos(const Square& s) { pos_ = s; }

    bool has_moved() const { return has_moved_; }
    void mark_moved() { has_moved_ = true; }

    void affiche() const;

    /**
     * @brief Check if moving this piece from `from` to `to` is geometrically legal
     *        (ignores obstacles and board context — that is handled by Echiquier).
     * @param from  Origin square.
     * @param to    Destination square.
     * @return true if the move shape is valid for this piece type.
     */
    virtual bool is_legal_move(const Square& from, const Square& to) const = 0;

    /**
     * @brief Returns all intermediate squares between `from` and `to` that must be empty.
     *        Used for sliding pieces (Rook, Bishop, Queen).
     */
    virtual std::vector<Square> path(const Square& from, const Square& to) const;

    /// Returns a one-char PGN letter for the piece type (e.g. 'R', 'N', ..., 'P').
    virtual char pgn_letter() const = 0;

    /// Returns true if this piece is a pawn (used for special pawn logic).
    virtual bool is_pawn() const { return false; }
    /// Returns true if this piece is a king.
    virtual bool is_king() const { return false; }
    /// Returns true if this piece is a rook.
    virtual bool is_rook() const { return false; }

protected:
    couleur_t   color_;
    std::string name_;
    int         id_;
    Square      pos_;
    bool        has_moved_ = false;
};

// ---------------------------------------------------------------------------
// Concrete piece classes
// ---------------------------------------------------------------------------

/// Rook (Tour)
class Tour : public Piece {
public:
    Tour(couleur_t c, const std::string& name, int id, const Square& pos)
        : Piece(c, name, id, pos) {}
    bool is_legal_move(const Square& from, const Square& to) const override;
    std::vector<Square> path(const Square& from, const Square& to) const override;
    char pgn_letter() const override { return 'R'; }
    bool is_rook() const override { return true; }
};

/// Knight (Cavalier)
class Cavalier : public Piece {
public:
    Cavalier(couleur_t c, const std::string& name, int id, const Square& pos)
        : Piece(c, name, id, pos) {}
    bool is_legal_move(const Square& from, const Square& to) const override;
    char pgn_letter() const override { return 'N'; }
};

/// Bishop (Fou)
class Fou : public Piece {
public:
    Fou(couleur_t c, const std::string& name, int id, const Square& pos)
        : Piece(c, name, id, pos) {}
    bool is_legal_move(const Square& from, const Square& to) const override;
    std::vector<Square> path(const Square& from, const Square& to) const override;
    char pgn_letter() const override { return 'B'; }
};

/// Queen (Dame)
class Dame : public Piece {
public:
    Dame(couleur_t c, const std::string& name, int id, const Square& pos)
        : Piece(c, name, id, pos) {}
    bool is_legal_move(const Square& from, const Square& to) const override;
    std::vector<Square> path(const Square& from, const Square& to) const override;
    char pgn_letter() const override { return 'Q'; }
};

/// King (Roi)
class Roi : public Piece {
public:
    Roi(couleur_t c, const std::string& name, int id, const Square& pos)
        : Piece(c, name, id, pos) {}
    bool is_legal_move(const Square& from, const Square& to) const override;
    char pgn_letter() const override { return 'K'; }
    bool is_king() const override { return true; }
};

/// Pawn (Pion)
class Pion : public Piece {
public:
    Pion(couleur_t c, const std::string& name, int id, const Square& pos)
        : Piece(c, name, id, pos) {}

    /**
     * @brief Geometric legality for pawn: forward advance or diagonal capture shape.
     *        The Echiquier must separately handle capture vs. advance logic.
     */
    bool is_legal_move(const Square& from, const Square& to) const override;
    char pgn_letter() const override { return 'P'; }
    bool is_pawn() const override { return true; }

    /// Returns true if `to` is a diagonal capture square (used by Echiquier).
    bool is_capture_move(const Square& from, const Square& to) const;
    /// Returns true if `to` is a straight advance (1 or 2 squares).
    bool is_advance_move(const Square& from, const Square& to) const;
    /// Returns true if this is a 2-square advance (for en passant tracking).
    bool is_double_advance(const Square& from, const Square& to) const;
};
