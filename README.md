# Chess (OOP, Console)

A console-based chess game in C++ written to demonstrate object-oriented programming.

## Design

- A `Piece` base class with derived pieces — `Pawn`, `Knight`, `Bishop`, `Rook`, `Queen`
- A `Board` class that owns the grid and drives the game via `board.play()`
- `utility` for shared helpers

The source lives under `BSAI24082_project_03/`.

## Build & run

- **Visual Studio:** open `BSAI24082_project_03/hehe chess.sln` and run.
- **Command line (from the project folder):**
  ```bash
  g++ *.cpp -o chess
  ./chess
  ```

The game runs in the terminal — pieces and the board are drawn as text.

> Note: this is a Windows project (uses `windows.h`).
