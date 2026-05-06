#pragma once
#include "echiquier.h"
#include <string>

/**
 * @brief Top-level game controller.
 *
 * Manages:
 *  - Turn alternation (White moves first)
 *  - User input parsing (standard moves, castling, /quit, /resign, /draw)
 *  - Promotion prompt
 *  - Check/checkmate/stalemate detection and reporting
 *  - Final position and result printing
 */
class Jeu {
public:
    Jeu();

    /// Display the chessboard.
    void affiche() const;

    /**
     * @brief Read one move from stdin and process it.
     * @return true if the game should stop (end of game or /quit).
     */
    bool coup();

    /**
     * @brief Process a move given as two algebraic squares (used by main).
     * @param orig  Origin square string, e.g. "b1".
     * @param dest  Destination square string, e.g. "c3".
     * @return true if the game ends after this move.
     */
    bool deplace(const std::string& orig, const std::string& dest);

    /// Print the final position and result to stdout.
    void print_result() const;

    /**
     * @brief Process a special command string (castling, /quit, /resign, /draw).
     * @param cmd  The full command string.
     * @return true if the game ends.
     */
    bool coup_from_string(const std::string& cmd);

private:
    Echiquier board_;
    couleur_t current_player_;
    std::string result_; ///< "1-0", "0-1", "1/2-1/2", "?-?"

    /// Advance to the next player's turn.
    void next_turn();

    /// Check for check/checkmate/stalemate after a move and update result_.
    /// @return true if the game is over.
    bool check_end_conditions();

    /// Validate that a string is a standard algebraic move pattern (e.g. "a1h8").
    static bool is_valid_move_input(const std::string& s);
    /// Validate kingside castling input.
    static bool is_kingside_castling(const std::string& s);
    /// Validate queenside castling input.
    static bool is_queenside_castling(const std::string& s);
};
