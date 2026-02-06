# PacMan

##Game startup:

- `No parameters` ... loads default map and difficulty
- `Path to the load file` ... loads provided map and difficulty

##During Game:

- `P/p` ... enters the menu and pauses the game

##Game Control:

- `w/UP key` - change direction up
- `s/DOWN key` - change direction down
- `a/LEFT key` - change direction left
- `d/RIGHT key` - change direction right

##Load File Structure

- `number of ghosts` (in range 0 - 4)
- `Player coordinates` (x y)
- `Ghosts coordinates` (x y - accordingly 4x in row)
- `Map dimensions` (x y)
- `Map`
	- `X` ... border
	- `.` ... dot
	- `E` ... doors (one space has to be free and direction up)
	- `B` ... bonus*
	- `G` ... energizer*
	- `T` ... teleport* (2x in the same row)
	- ` ` ... blank space
- `Points achieved*`
- `Lives remaining*`
- `Smallest ghost start cycle*`

	Properties marked with * are optional and do not need to be present.
