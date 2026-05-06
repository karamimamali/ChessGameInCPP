#pragma once
#include <string>
#include <stdexcept>

/**
 * @brief Represents a square on the chessboard.
 *
 * Provides conversion between algebraic notation (e.g. "a1") and
 * internal (row, col) indices [0..7].
 */
class Square {
public:
    /// Default constructor: creates an invalid square.
    Square();

    /// Construct from algebraic notation, e.g. Square("a1") -> row=0, col=0.
    explicit Square(const std::string& algebraic);

    /// Construct from row and column indices [0..7].
    Square(int row, int col);

    int get_row() const { return row_; }
    int get_col() const { return col_; }

    /// Returns algebraic notation string, e.g. "a1".
    std::string to_string() const;

    bool is_valid() const;

    bool operator==(const Square& other) const;
    bool operator!=(const Square& other) const;

private:
    int row_; ///< 0-based row index (row 0 = rank 1)
    int col_; ///< 0-based column index (col 0 = file 'a')
};
