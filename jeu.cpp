#include "jeu.h"
#include <iostream>
#include <regex>

Jeu::Jeu() : current_player_(Blanc), result_("?-?") {}

void Jeu::affiche() const {
    board_.affiche();
}

void Jeu::next_turn() {
    current_player_ = (current_player_ == Blanc) ? Noir : Blanc;
}

bool Jeu::is_valid_move_input(const std::string& s) {
    static const std::regex pattern("[a-h][1-8][a-h][1-8]");
    return std::regex_match(s, pattern);
}

bool Jeu::is_kingside_castling(const std::string& s) {
    static const std::regex pattern("(O|o|0)-(O|o|0)");
    return std::regex_match(s, pattern);
}

bool Jeu::is_queenside_castling(const std::string& s) {
    static const std::regex pattern("(O|o|0)-(O|o|0)-(O|o|0)");
    return std::regex_match(s, pattern);
}

bool Jeu::check_end_conditions() {
    couleur_t opp = (current_player_ == Blanc) ? Noir : Blanc;

    if (board_.is_checkmate(opp)) {
        std::cout << "Checkmate! " << (current_player_ == Blanc ? "White" : "Black") << " wins!\n";
        result_ = (current_player_ == Blanc) ? "1-0" : "0-1";
        return true;
    }
    if (board_.is_stalemate(opp)) {
        std::cout << "Stalemate! Draw.\n";
        result_ = "1/2-1/2";
        return true;
    }
    if (board_.is_in_check(opp)) {
        std::cout << (opp == Blanc ? "White" : "Black") << " king is in check!\n";
    }
    return false;
}

bool Jeu::deplace(const std::string& orig, const std::string& dest) {
    try {
        Square from(orig), to(dest);
        bool ok = board_.deplace(from, to, current_player_);
        if (ok) {
            next_turn();
            return check_end_conditions();
        }
    } catch (const std::invalid_argument& e) {
        std::cout << "-> Invalid input: " << e.what() << "\n";
    }
    return false;
}

bool Jeu::coup() {
    std::string input;
    std::cout << (current_player_ == Blanc ? "White" : "Black")
              << " to move. Move (eg. a1a8, O-O, O-O-O, /quit, /resign, /draw)? ";

    if (!(std::cin >> input)) {
        // EOF
        print_result();
        return true;
    }

    if (input == "/quit") {
        result_ = "?-?";
        print_result();
        return true;
    }
    if (input == "/resign") {
        result_ = (current_player_ == Blanc) ? "0-1" : "1-0";
        std::cout << (current_player_ == Blanc ? "White" : "Black") << " resigns.\n";
        print_result();
        return true;
    }
    if (input == "/draw") {
        result_ = "1/2-1/2";
        std::cout << "Draw agreed.\n";
        print_result();
        return true;
    }

    // Queenside castling must be checked before kingside (longer string)
    if (is_queenside_castling(input)) {
        bool ok = board_.castle_queenside(current_player_);
        if (ok) {
            next_turn();
            return check_end_conditions();
        }
        return false;
    }
    if (is_kingside_castling(input)) {
        bool ok = board_.castle_kingside(current_player_);
        if (ok) {
            next_turn();
            return check_end_conditions();
        }
        return false;
    }

    if (!is_valid_move_input(input)) {
        std::cout << "-> Unrecognized input. Use algebraic notation (e.g. e2e4).\n";
        return false;
    }

    std::string orig = input.substr(0, 2);
    std::string dest = input.substr(2, 2);
    return deplace(orig, dest);
}

void Jeu::print_result() const {
    std::cout << board_.canonical_position() << " " << result_ << "\n";
}

bool Jeu::coup_from_string(const std::string& cmd) {
    if (is_queenside_castling(cmd)) {
        bool ok = board_.castle_queenside(current_player_);
        if (ok) { next_turn(); return check_end_conditions(); }
        return false;
    }
    if (is_kingside_castling(cmd)) {
        bool ok = board_.castle_kingside(current_player_);
        if (ok) { next_turn(); return check_end_conditions(); }
        return false;
    }
    return false;
}
