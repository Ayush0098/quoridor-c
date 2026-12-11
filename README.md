# Quoridor in C

A two-player Quoridor game in C, played in the terminal. My Computer Programming project at IIIT Hyderabad, Monsoon 2026, built in three phases.

You can also [try the wall rule in your browser](https://ayushraj31.vercel.app/#project-quoridor).

```
    a   b   c   d   e   f   g   h   i
  +---+---+---+---+---+---+---+---+---+
9 | .   .   .   .   .   .   .   .   . | 9
  +   +   +   +   +   +   +   +   +   +
8 | .   .   .   .   2   .   .   .   . | 8
  +   +   +   +-------+   +   +   +   +
7 | .   .   .   .   .   .   .   .   . | 7
  +   +   +   +   +   +   +   +   +   +
6 | .   .   .   .   .   .   .   .   . | 6
  +   +   +   +   +   +   +   +   +   +
5 | .   .   .   .   .   .   .   .   . | 5
  +   +   +   +   +   +-------+   +   +
4 | .   .   .   .   ? | .   .   .   . | 4
  +   +   +   +   +   |   +   +   +   +
3 | .   .   .   ?   1 | .   .   .   . | 3
  +   +   +   +   +   +   +   +   +   +
2 | .   .   .   .   ?   .   .   .   . | 2
  +   +   +   +   +   +   +   +   +   +
1 | .   .   .   .   .   .   .   .   . | 1
  +---+---+---+---+---+---+---+---+---+
    a   b   c   d   e   f   g   h   i
Player 1 Walls Remaining: 9
Player 1 turn: _
```

Real output from the game, mid-match. The `?` marks show where player 1 can move.

### Project Details
The game displays a 9 × 9 board. Player 1 starts at e1 and tries to reach row 9, while Player 2 starts at e9 and tries to reach row 1. The players take turns moving their pawns or placing walls.

### How to Build and Run

You need GCC 14 or newer (for `-std=c23`). Open a terminal in the project folder and run:

```sh
gcc -std=c23 -Wall -Wextra -Iinclude main.c src/init.c src/print.c src/moves.c src/path.c src/input.c -o quoridor.exe
```

Or use the Makefile (`make`, or `mingw32-make` with MinGW on Windows).

On Windows, run the game with:

```powershell
.\quoridor.exe
```

### How to Play

Enter a three-character command on your turn:

- `ME2` moves your pawn to e2. The board marks the squares you can move to with `?`.
- `HD3` places a horizontal wall above d3 and e3.
- `VE7` places a vertical wall to the right of e7 and e8.
- `quit` closes the game.

Commands work in lowercase too. A pawn moves one square up, down, left or right, and can't move through a wall. If the other pawn is right next to you, you can jump over it, and if a wall or the board edge is behind it, you can move diagonally to either side of it instead. Walls go from `a1` to `h8` so that they fit on the board. Each player has 10 walls, and each one can be horizontal or vertical. A wall that would leave either player with no way to reach their goal row is not allowed. An invalid command doesn't use up your turn.

### Features

- Board display with pawns, walls and the available moves.
- One-square moves, jumps and diagonal moves, blocked by walls.
- Wall placement with board-edge checks, wall counts, and overlap and crossing checks.
- Path check: before a wall is placed, a recursive search makes sure both players can still reach their goal row.
- Winning by reaching the opposite side.
- Input checks: commands that aren't exactly three characters are rejected, and `quit` or Ctrl+Z / Ctrl+D closes the game.

---

### File Structure

```
├── main.c                 # Game loop and turns
├── src/init.c             # Starting game state
├── src/print.c            # Board display
├── src/moves.c            # Allowed pawn moves (steps, jumps, diagonals)
├── src/path.c             # Path check: can both players still reach their goal row
├── src/input.c            # Reading commands, moving the pawn and placing walls
├── include/               # Header files
├── Makefile               # Build automation
└── README.md              # Documentation & running instructions
```