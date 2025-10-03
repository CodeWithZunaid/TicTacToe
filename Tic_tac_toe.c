#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define BOARD_SIZE 3
#define X 'X'
#define O 'O'

// ANSI Colors
#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define BLUE "\033[1;34m"
#define MAGENTA "\033[1;35m"
#define CYAN "\033[1;36m"
#define RESET "\033[0m"

typedef struct
{
    int player;
    int computer;
    int draw;
} Score;

int difficulty;
Score score = {.player = 0, .computer = 0, .draw = 0};

// Function Declarations
void input_difficulty();
void clear_screen();
void print_board(char board[BOARD_SIZE][BOARD_SIZE]);
int check_win(char board[BOARD_SIZE][BOARD_SIZE], char player);
int check_draw(char board[BOARD_SIZE][BOARD_SIZE]);
void play_game();
void player_move(char board[BOARD_SIZE][BOARD_SIZE]);
void computer_move(char board[BOARD_SIZE][BOARD_SIZE]);
int is_valid_move(char board[BOARD_SIZE][BOARD_SIZE], int row, int col);
void flush_input();
void share_result(char board[BOARD_SIZE][BOARD_SIZE], char *result_text);

// Main Function
int main()
{
    srand(time(NULL));
    int choice;

    input_difficulty();

    do
    {
        play_game();
        printf("\n" CYAN "Play again? (1 for yes, 0 for no): " RESET);
        scanf("%d", &choice);
        flush_input();
    } while (choice == 1);

    printf("\n" MAGENTA "Bye Bye, thanks for playing! 🎉" RESET "\n");
    return 0;
}

// Flush Input Buffer
void flush_input()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

// Share Result
void share_result(char board[BOARD_SIZE][BOARD_SIZE], char *result_text)
{
    FILE *fp = fopen("tic_tac_toe_share.txt", "w");
    if (!fp)
    {
        printf(RED "Error: Cannot create share file.\n" RESET);
        return;
    }

    fprintf(fp, "🎮 Tic Tac Toe Result 🎮\n");
    fprintf(fp, "%s\n\n", result_text);

    fprintf(fp, "Final Board:\n");
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            fprintf(fp, " %c ", board[i][j]);
            if (j < BOARD_SIZE - 1)
                fprintf(fp, "|");
        }
        fprintf(fp, "\n");
        if (i < BOARD_SIZE - 1)
            fprintf(fp, "---+---+---\n");
    }

    fprintf(fp, "\nScore: Player X: %d | Computer O: %d | Draws: %d\n", score.player, score.computer, score.draw);
    fclose(fp);

    printf(GREEN "\n✅ Game result saved to tic_tac_toe_share.txt! You can now share it.\n" RESET);
}

// Play Single Game
void play_game()
{
    char board[BOARD_SIZE][BOARD_SIZE] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '}};

    char current_player = rand() % 2 == 0 ? X : O;
    print_board(board);
    char result_text[50] = "Draw"; // default

    while (1)
    {
        if (current_player == X)
        {
            player_move(board);
            print_board(board);
            if (check_win(board, X))
            {
                score.player++;
                printf(GREEN "Congratulations! You have won! 🎉\n" RESET);
                snprintf(result_text, sizeof(result_text), "Player X Wins!");
                break;
            }
            current_player = O;
        }
        else
        {
            computer_move(board);
            print_board(board);
            if (check_win(board, O))
            {
                score.computer++;
                printf(RED "You lost. Better luck next time! 😢\n" RESET);
                snprintf(result_text, sizeof(result_text), "Computer O Wins!");
                break;
            }
            current_player = X;
        }

        if (check_draw(board))
        {
            score.draw++;
            printf(YELLOW "\n🤝 It's a draw!\n" RESET);
            snprintf(result_text, sizeof(result_text), "Draw");
            break;
        }
    }

    // After game ends, save shareable result
    share_result(board, result_text);
}

// Check Valid Move
int is_valid_move(char board[BOARD_SIZE][BOARD_SIZE], int row, int col)
{
    return !(row < 0 || col < 0 || row > 2 || col > 2 || board[row][col] != ' ');
}

// Player Move
void player_move(char board[BOARD_SIZE][BOARD_SIZE])
{
    int count = 0, x, y;
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            if (board[i][j] == ' ')
            {
                count++;
                x = i;
                y = j;
            }

    if (count == 1)
    {
        board[x][y] = X;
        return;
    }

    int row, col;
    do
    {
        printf("\n" CYAN "Your turn (X)" RESET);
        printf("\nEnter row and column (1-3): ");
        scanf("%d %d", &row, &col);
        flush_input();
        row--;
        col--;
    } while (!is_valid_move(board, row, col));

    board[row][col] = X;
}

// Computer Move
void computer_move(char board[BOARD_SIZE][BOARD_SIZE])
{
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            if (board[i][j] == ' ')
            {
                board[i][j] = O;
                if (check_win(board, O))
                    return;
                board[i][j] = ' ';
            }

    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            if (board[i][j] == ' ')
            {
                board[i][j] = X;
                if (check_win(board, X))
                {
                    board[i][j] = O;
                    return;
                }
                board[i][j] = ' ';
            }

    if (difficulty == 2)
    {
        if (board[1][1] == ' ')
        {
            board[1][1] = O;
            return;
        }
        int corner[4][2] = {{0, 0}, {0, 2}, {2, 0}, {2, 2}};
        for (int i = 0; i < 4; i++)
            if (board[corner[i][0]][corner[i][1]] == ' ')
            {
                board[corner[i][0]][corner[i][1]] = O;
                return;
            }
    }

    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            if (board[i][j] == ' ')
            {
                board[i][j] = O;
                return;
            }
}

// Check Win
int check_win(char board[BOARD_SIZE][BOARD_SIZE], char player)
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return 1;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return 1;
    }
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player))
        return 1;
    return 0;
}

// Check Draw
int check_draw(char board[BOARD_SIZE][BOARD_SIZE])
{
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            if (board[i][j] == ' ')
                return 0;
    return 1;
}

// Print Board
void print_board(char board[BOARD_SIZE][BOARD_SIZE])
{
    clear_screen();
    printf(YELLOW "=============================\n" RESET);
    printf(GREEN "      🎮 Tic Tac Toe 🎮\n" RESET);
    printf(YELLOW "=============================\n" RESET);
    printf("Score - " RED "Player X: %d " RESET BLUE "Computer O: %d " RESET CYAN "Draws: %d\n" RESET,
           score.player, score.computer, score.draw);

    for (int i = 0; i < BOARD_SIZE; i++)
    {
        printf("\n");
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            char symbol = board[i][j];
            if (symbol == X)
                printf(RED " %c " RESET, symbol);
            else if (symbol == O)
                printf(BLUE " %c " RESET, symbol);
            else
                printf("   ");
            if (j < BOARD_SIZE - 1)
                printf("|");
        }
        if (i < BOARD_SIZE - 1)
            printf("\n---+---+---");
    }
    printf("\n\n");
}

// --- Input Difficulty ---
void input_difficulty()
{
    while (1)
    {
        printf("\n" YELLOW "Select difficulty level:" RESET);
        printf("\n1. Human (Standard)");
        printf("\n2. God (Impossible to win)");
        printf("\nEnter your choice: ");
        scanf("%d", &difficulty);
        flush_input();
        if (difficulty != 1 && difficulty != 2)
            printf(RED "\n❌ Incorrect choice! Enter (1/2)\n" RESET);
        else
            break;
    }
}

// Clear Screen
void clear_screen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}