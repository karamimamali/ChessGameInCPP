# Chess — OOP Mini-Project (C++)

## Overview

A complete text-mode chess game implemented in C++ using object-oriented programming principles: encapsulation, inheritance, and polymorphism.

## Features Implemented

### Level 1 — Base ✓
- Full board display with Unicode chess symbols
- Turn alternation (White moves first)
- Algebraic notation input (e.g. `e2e4`)
- Move legality:
  - Geometric validation per piece type
  - Obstacle/path detection for sliding pieces (Rook, Bishop, Queen)
  - Pawn advance (1 or 2 squares), capture diagonally, double-advance from start
  - Friendly-fire prevention
- Game termination: `/quit`, `/resign`, `/draw`
- Final canonical position + result printed on last stdout line

### Level 2 — Check Detection ✓
- After every move, checks if the opponent king is in check
- Prevents any move that would leave one's own king in check

### Level 3 — Special Moves ✓
- **En passant**: correctly tracked via `en_passant_target_` square
- **Castling**: kingside (`O-O`) and queenside (`O-O-O`), with all validity checks:
  - King and rook have not moved
  - Path clear
  - King not in check, not passing through attacked squares
- **Pawn promotion**: prompts for piece choice (`Q/R/B/N`) on reaching the back rank

### Level 4 — Checkmate and Stalemate ✓
- Checkmate detection: king in check with no legal moves → game ends
- Stalemate detection: no legal moves but not in check → draw

## Project Structure

| File | Responsibility |
|------|---------------|
| `square.h/cpp` | `Square` class: algebraic ↔ index coordinate conversion |
| `piece.h/cpp` | Abstract `Piece` base + concrete classes: `Tour`, `Cavalier`, `Fou`, `Dame`, `Roi`, `Pion` |
| `echiquier.h/cpp` | `Echiquier` class: board storage, move execution, check/mate detection |
| `jeu.h/cpp` | `Jeu` class: game controller, input parsing, turn management |
| `main.cpp` | Entry point |
| `Makefile` | Separate compilation rules |

## Design Decisions

- **Polymorphism**: each piece overrides `is_legal_move()` and optionally `path()` (for sliding pieces).
- **Piece ownership**: `Echiquier` owns all `Piece*` instances via `std::vector<Piece*> pieces[2]`. Captured pieces are marked with an invalid position (`Square(-1,-1)`) but not deleted until the game ends — this simplifies undo in check simulation.
- **Check simulation**: uses a lightweight in-place mutate-and-restore approach in `move_leaves_king_in_check()`, avoiding a full board copy.
- **En passant**: tracked by `en_passant_target_` (the square "behind" a double-advanced pawn), reset after any other move.
- **Canonical position**: traverses squares a1→h8 and outputs `wR`, `bK`, etc., matching the expected test format exactly.

## Compilation

```bash
make
```

This produces the `chess` executable.

## Running

### Interactive
```bash
./chess
```

### From file (for automated testing)
```bash
cat game.txt | ./chess
# Strip comment lines first:
grep -v "^#" game.txt | ./chess
```

## Input Format

| Input | Meaning |
|-------|---------|
| `e2e4` | Move piece from e2 to e4 |
| `O-O` | Kingside castling |
| `O-O-O` | Queenside castling |
| `/quit` | Quit (result: `?-?`) |
| `/resign` | Current player resigns |
| `/draw` | Agree to draw |

## Output Format (last line)

```
<canonical_position> <result>
```

Where result is one of: `1-0`, `0-1`, `1/2-1/2`, `?-?`.

## Bonus Features

- Full check detection prevents illegal moves that expose one's own king
- Castling verifies king does not pass through attacked squares (Level 3 bonus)
- EOF on stdin is handled gracefully
- Warnings treated as errors during compilation (`-Wall -Wextra -pedantic`)
