
#include <stdio.h>

// Function to display the board
void displayBoard(char board[3][3])
{
    printf("\n");

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            printf(" %c ", board[i][j]);

            if (j < 2)
                printf("|");
        }

        printf("\n");

        if (i < 2)
            printf("---+---+---\n");
    }
}

char checkWinner(char board[3][3])
{
    // Check all 3 rows
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
        {
            return board[i][0];
        }
    }

    // Check all 3 columns
    for (int j = 0; j < 3; j++)
    {
        if (board[0][j] == board[1][j] &&
            board[1][j] == board[2][j])
        {
            return board[0][j];
        }
    }

    // Check first diagonal
    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
    {
        return board[0][0];
    }

    // Check second diagonal
    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
    {
        return board[0][2];
    }

    return '\0';
}

int main()
{
    // Scoreboard variables
    int scoreX = 0;
    int scoreO = 0;
    int draws = 0;
    char playAgain;

    do
    {
        // Reset the board for a new game
        char board[3][3] = {
            {'1', '2', '3'},
            {'4', '5', '6'},
            {'7', '8', '9'}
        };

        char currentPlayer = 'X';
        char winner = '\0';

        int position, row, col;
        int turns = 0;

        printf("\nWELCOME TO TIC TAC TOE!\n");

        displayBoard(board);

        // Main game loop
        while (turns < 9)
        {
            printf("\nPlayer %c, enter position (1-9): ",
                   currentPlayer);

            if (scanf("%d", &position) != 1)
            {
                printf("Invalid input! Enter a number.\n");

                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF)
                {
                }

                continue;
            }

            if (position < 1 || position > 9)
            {
                printf("Invalid position! Choose 1 to 9.\n");
                continue;
            }

            row = (position - 1) / 3;
            col = (position - 1) % 3;

            if (board[row][col] == 'X' ||
                board[row][col] == 'O')
            {
                printf("Position already occupied! Try again.\n");
                continue;
            }

            board[row][col] = currentPlayer;

            displayBoard(board);

            turns++;

            winner = checkWinner(board);

            if (winner != '\0')
            {
                printf("\nPlayer %c wins!\n", winner);
                break;
            }

            if (currentPlayer == 'X')
                currentPlayer = 'O';
            else
                currentPlayer = 'X';
        }

        // Update scoreboard
        if (winner == 'X')
            scoreX++;
        else if (winner == 'O')
            scoreO++;
        else
        {
            draws++;
            printf("\nIt's a Draw!\n");
        }

        // Display scoreboard
        printf("\n===== SCOREBOARD =====\n");
        printf("Player X Wins: %d\n", scoreX);
        printf("Player O Wins: %d\n", scoreO);
        printf("Draws: %d\n", draws);
        printf("======================\n");

        // Ask to play again
        printf("\nDo you want to play again? (Y/N): ");
        scanf(" %c", &playAgain);

    } while (playAgain == 'Y' || playAgain == 'y');

    printf("\nThanks for playing Tic Tac Toe!\n");

    return 0;
}

