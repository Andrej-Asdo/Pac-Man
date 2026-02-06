# Pac-Man

Small console-based Pac-Man clone built with C++ and ncurses.

## Build

- Linux / WSL / MSYS: run

```
make
```

- To run directly without `make`:

```
g++ -std=c++17 -g src/*.cpp -o kapusan1 -lncurses
```

On Windows use WSL or MSYS/MinGW that provides `make` and `ncurses` (or build inside WSL).

## Run

- Run default map and difficulty:

```
make run
```

- Run with a custom map/load file:

```
./kapusan1 path/to/map.txt
```

## Controls

- Move: `w`/`a`/`s`/`d` or arrow keys
- Pause / menu: `p` or `P`

## Custom map / Load file format

Create a plain text file. Fields appear in this order (lines or whitespace-separated values):

1. Number of ghosts (0–4)
2. Player coordinates: `x y`
3. Ghost coordinates: `x y` (up to 4 pairs, one per ghost)
4. Map dimensions: `width height` (numbers)
5. Map body: `height` lines, each `width` characters
6. Optional values (may be omitted): points achieved, lives remaining, smallest ghost start cycle

Map legend (characters used in the map body):

- `X` — border
- `.` — dot (pellet)
- `E` — door (one adjacent space must be free and the open direction is up)
- `B` — bonus (optional)
- `G` — energizer (optional)
- `T` — teleport (must appear exactly twice in the same row)
- ` ` (space) — empty/walkable

Notes and hints:

- Teleports: place two `T` characters in the same row to create a pair.
- Doors: an `E` cell requires one free adjacent cell above it to act as the door exit.
- Rows must match the declared width exactly (including spaces).

## Minimal example map file

```
2
5 7
3 3 10 3
21 13
XXXXXXXXXXXXXXXXXXXXX
X...................X
X.XXX.XXX.XXX.XXX.X
X.T.......E......T.X
X.XXX.XXX.XXX.XXX.X
X...................X
XXXXXXXXXXXXXXXXXXXXX
```

In the example above:
- `2` ghosts
- player at `5 7`
- two ghosts at `3 3` and `10 3`
- map width `21`, height `13` and the 13 map rows follow

Save your file (for example `my-map.txt`) and run `./kapusan1 my-map.txt`.

## Tips

- Start with a small map while testing coordinates and teleports.
- If the game crashes or doesn't show correctly, verify the map dimensions exactly match the map body and there are exactly two `T` per teleport pair.

## Where to look in the source

- Main sources are in `src/` (game logic, `Board.cpp`, `Game.cpp`, `Pacman.cpp`, `Ghost*.cpp`).
