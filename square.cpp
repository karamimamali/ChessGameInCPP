#include "square.h"
#include <stdexcept>

Square::Square() : row_(-1), col_(-1) {}

Square::Square(const std::string& algebraic) {
    if (algebraic.size() < 2)
        throw std::invalid_argument("Invalid algebraic notation: " + algebraic);
    col_ = algebraic[0] - 'a';
    row_ = algebraic[1] - '1';
    if (col_ < 0 || col_ > 7 || row_ < 0 || row_ > 7)
        throw std::invalid_argument("Square out of bounds: " + algebraic);
}

Square::Square(int row, int col) : row_(row), col_(col) {}

std::string Square::to_string() const {
    std::string s;
    s += (char)('a' + col_);
    s += (char)('1' + row_);
    return s;
}

bool Square::is_valid() const {
    return row_ >= 0 && row_ <= 7 && col_ >= 0 && col_ <= 7;
}

bool Square::operator==(const Square& other) const {
    return row_ == other.row_ && col_ == other.col_;
}

bool Square::operator!=(const Square& other) const {
    return !(*this == other);
}
