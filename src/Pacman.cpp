#include "Game.hpp"
#include "CPlayer.hpp"
#include "CTile.hpp"

#include <ncurses.h>

int main(int argc, char * argv[])
{
    /* Load map path from arguments */
    std::string mapPath;
    if(argc == 2)
        mapPath = argv[1];
    else
        mapPath = "./examples/defaultMap";

    /* Begin game */
    initscr();
    start_color();
    refresh();
    Game game(mapPath);
    try
    {
        game.renderMap();
    }
    catch(const std::exception& e)
    {
        endwin();
        std::cerr << e.what() << '\n';
        return 1;
    }
    Board board(game.getHeigth(),game.getWidth());
    game.startGame(board);
    /* Output of the pause menu */
    int output = 1;
    board.refresh();
    /* Set the input timeout to 500 ms */
    board.setTimeout(500);
    // Game loop
    while(! game.gameOver() )
    {
        // Get input
        chtype input = board.getInput();

        // Process the input
        output = game.processInput(input, board);
        if(output == 2)
            break;

        // Update the game state
        game.update(board);

        // Redraw changes
        game.redraw(board);

        // Refresh the window
        board.refresh();
    }
    
    /* Get end info and show end screen */
    if(output != 2)
    {
        std::pair<int, std::string> endInfo = game.getEnd();
        board.showEndScreen(endInfo.second, endInfo.first);
    }

    /* End the game */
    endwin();
    return 0;
}