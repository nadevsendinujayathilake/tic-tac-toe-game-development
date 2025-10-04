/* tic_tac_toe_simple.c
   Very simple and heavily commented Tic-Tac-Toe for the SE1012 assignment.
   - N x N board where 3 <= N <= 10 (dynamic memory)
   - Part1: Two human players (X and O)
   - Part2: User (X) vs Computer (O) - computer picks random empty cell
   - Part3: Three players (X, O, Z) with simple role selection per player
   - After every move the board is printed and the state is appended to "gamelog.txt"
   - This file is written in plain C using simple constructs so it's easy to explain
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

/* ---------------- constants ---------------- */
#define MIN_N 3
#define MAX_N 10
#define LOG_FILE "gamelog.txt"

/* ---------------- helper function prototypes ---------------- */
/* board functions */
char **make_board(int n);
void free_board(char **board, int n);
void clear_board(char **board, int n);
void print_board(char **board, int n);
void log_board(char **board, int n, const char *msg);

/* move functions */
int valid_move(char **board, int n, int r, int c); /* r,c are 0-based */
void place(char **board, int r, int c, char symbol);
void get_move_from_user(char **board, int n, int *out_r, int *out_c);
void get_random_move(char **board, int n, int *out_r, int *out_c);

/* check functions */
int check_win(char **board, int n, char symbol);
int check_draw(char **board, int n);

/* game modes */
void mode_two_players(char **board, int n);
void mode_vs_computer(char **board, int n);
void mode_three_players(char **board, int n);

/* ---------------- main ---------------- */
int main(void) {
    int n;
    int mode;

    /* seed random for computer moves */
    srand((unsigned) time(NULL));

    /* ask board size in a simple loop (keeps asking until valid) */
    while (1) {
        printf("Enter board size N (3 - 10): ");
        if (scanf("%d", &n) != 1) {
            /* clear bad input */
            while (getchar() != '\n');
            printf("Please enter a number.\n");
            continue;
        }
        if (n < MIN_N || n > MAX_N) {
            printf("Choose N between %d and %d.\n", MIN_N, MAX_N);
            continue;
        }
        break;
    }

    /* ask which mode */
    printf("\nChoose mode:\n");
    printf("1 - Two human players (X vs O)\n");
    printf("2 - You (X) vs Computer (O)\n");
    printf("3 - Three players (X, O, Z)\n");
    while (1) {
        printf("Enter 1, 2 or 3: ");
        if (scanf("%d", &mode) != 1) {
            while (getchar() != '\n');
            printf("Invalid input.\n");
            continue;
        }
        if (mode < 1 || mode > 3) {
            printf("Enter 1, 2 or 3.\n");
            continue;
        }
        break;
    }

    /* create board */
    char **board = make_board(n);
    if (!board) {
        printf("Memory error. Exiting.\n");
        return 1;
    }
    clear_board(board, n);

    /* reset log file at start */
    FILE *f = fopen(LOG_FILE, "w");
    if (f) {
        fprintf(f, "Tic-Tac-Toe log: new game, N=%d\n\n", n);
        fclose(f);
    } else {
        printf("Warning: Cannot open log file '%s' for writing.\n", LOG_FILE);
    }

    /* run the chosen mode */
    if (mode == 1) mode_two_players(board, n);
    else if (mode == 2) mode_vs_computer(board, n);
    else mode_three_players(board, n);

    free_board(board, n);
    return 0;
}

/* ---------------- board functions ---------------- */

/* allocate a board as array of strings (each row a char array) */
char **make_board(int n) {
    char **b = (char **) malloc(n * sizeof(char *));
    if (!b) return NULL;
    for (int i = 0; i < n; i++) {
        b[i] = (char *) malloc((n + 1) * sizeof(char)); /* +1 for safety */
        if (!b[i]) {
            /* free already allocated rows then return NULL */
            for (int j = 0; j < i; j++) free(b[j]);
            free(b);
            return NULL;
        }
    }
    return b;
}

/* free memory used by board */
void free_board(char **board, int n) {
    for (int i = 0; i < n; i++) free(board[i]);
    free(board);
}

/* put '.' in every cell to mark empty */
void clear_board(char **board, int n) {
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) board[r][c] = '.';
        board[r][n] = '\0';
    }
}

/* print board in an easy to read way with row/col numbers */
void print_board(char **board, int n) {
    printf("\n   ");
    for (int c = 0; c < n; c++) printf("%2d ", c + 1);
    printf("\n");
    for (int r = 0; r < n; r++) {
        printf("%2d ", r + 1);
        for (int c = 0; c < n; c++) {
            printf(" %c ", board[r][c]);
        }
        printf("\n");
    }
    printf("\n");
}

/* add board state to log file with a small message */
void log_board(char **board, int n, const char *msg) {
    FILE *f = fopen(LOG_FILE, "a");
    if (!f) return; /* if file fails, do not stop the game */
    fprintf(f, "%s\n", msg);
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            fputc(board[r][c], f);
            if (c < n - 1) fputc(' ', f);
        }
        fputc('\n', f);
    }
    fputc('\n', f);
    fclose(f);
}

/* ---------------- move functions ---------------- */

/* check whether move is inside board and cell empty */
int valid_move(char **board, int n, int r, int c) {
    if (r < 0 || r >= n) return 0;
    if (c < 0 || c >= n) return 0;
    if (board[r][c] != '.') return 0;
    return 1;
}

/* place symbol (e.g., 'X') at r,c (0-based) */
void place(char **board, int r, int c, char symbol) {
    board[r][c] = symbol;
}

/* get move from user: ask for two numbers row and column */
void get_move_from_user(char **board, int n, int *out_r, int *out_c) {
    int r, c;
    while (1) {
        printf("Enter row and column (for example: 2 3): ");
        if (scanf("%d %d", &r, &c) != 2) {
            /* clear input */
            while (getchar() != '\n');
            printf("Bad input. Please enter two numbers.\n");
            continue;
        }
        r--; c--; /* convert to 0-based */
        if (!valid_move(board, n, r, c)) {
            printf("Invalid move. Either out of range or not empty.\n");
            continue;
        }
        break;
    }
    *out_r = r;
    *out_c = c;
}

/* simple computer move:
   collect list of empty cells then pick one randomly */
void get_random_move(char **board, int n, int *out_r, int *out_c) {
    int max = n * n;
    /* simple array to collect empty cells */
    int (*list)[2] = malloc(max * sizeof *list);
    if (!list) {
        /* fallback: try random picks (rare) */
        int tries = 0;
        while (tries < 1000) {
            int r = rand() % n;
            int c = rand() % n;
            if (valid_move(board, n, r, c)) {
                *out_r = r;
                *out_c = c;
                return;
            }
            tries++;
        }
        /* if still nothing, return -1 to signal no move */
        *out_r = -1; *out_c = -1;
        return;
    }

    int count = 0;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (board[r][c] == '.') {
                list[count][0] = r;
                list[count][1] = c;
                count++;
            }
        }
    }

    if (count == 0) {
        /* board full */
        free(list);
        *out_r = -1; *out_c = -1;
        return;
    }

    int idx = rand() % count;
    *out_r = list[idx][0];
    *out_c = list[idx][1];
    free(list);
}

/* ---------------- check functions ---------------- */

/* check if symbol has N in a row horizontally, vertically, or diagonally */
int check_win(char **board, int n, char symbol) {
    /* check rows */
    for (int r = 0; r < n; r++) {
        int all = 1; /* assume row is all symbol */
        for (int c = 0; c < n; c++) {
            if (board[r][c] != symbol) { all = 0; break; }
        }
        if (all) return 1;
    }

    /* check columns */
    for (int c = 0; c < n; c++) {
        int all = 1;
        for (int r = 0; r < n; r++) {
            if (board[r][c] != symbol) { all = 0; break; }
        }
        if (all) return 1;
    }

    /* main diagonal (top-left to bottom-right) */
    {
        int all = 1;
        for (int i = 0; i < n; i++) {
            if (board[i][i] != symbol) { all = 0; break; }
        }
        if (all) return 1;
    }

    /* anti-diagonal (top-right to bottom-left) */
    {
        int all = 1;
        for (int i = 0; i < n; i++) {
            if (board[i][n - 1 - i] != symbol) { all = 0; break; }
        }
        if (all) return 1;
    }

    return 0; /* no win */
}

/* check board full with no empty cells */
int check_draw(char **board, int n) {
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (board[r][c] == '.') return 0;
        }
    }
    return 1;
}

/* ---------------- game modes ---------------- */

/* simple two human players */
void mode_two_players(char **board, int n) {
    char s1 = 'X';
    char s2 = 'O';
    int turn = 0; /* 0 -> X, 1 -> O */
    int r, c;
    char msg[128];

    printf("\nTwo players: Player1 = X, Player2 = O. X goes first.\n");
    print_board(board, n);
    log_board(board, n, "Start: Two players");

    while (1) {
        if (turn == 0) printf("Player 1 (X) move.\n");
        else printf("Player 2 (O) move.\n");

        get_move_from_user(board, n, &r, &c);
        place(board, r, c, (turn == 0) ? s1 : s2);

        /* show and log */
        print_board(board, n);
        snprintf(msg, sizeof(msg), "Move: %c to %d,%d", (turn == 0) ? s1 : s2, r + 1, c + 1);
        log_board(board, n, msg);

        /* check win or draw immediately */
        if (check_win(board, n, (turn == 0) ? s1 : s2)) {
            printf("Player %d (%c) wins!\n", (turn == 0) ? 1 : 2, (turn == 0) ? s1 : s2);
            snprintf(msg, sizeof(msg), "Result: Player %d (%c) wins", (turn == 0) ? 1 : 2, (turn == 0) ? s1 : s2);
            log_board(board, n, msg);
            break;
        }
        if (check_draw(board, n)) {
            printf("Game is a draw.\n");
            log_board(board, n, "Result: Draw");
            break;
        }

        /* switch player */
        turn = 1 - turn;
    }
}

/* user (X) vs computer (O). user goes first. computer is random. */
void mode_vs_computer(char **board, int n) {
    char user = 'X';
    char comp = 'O';
    int turn = 0; /* 0 user, 1 computer */
    int r, c;
    char msg[128];

    printf("\nYou are X. Computer is O. You go first.\n");
    print_board(board, n);
    log_board(board, n, "Start: User vs Computer");

    while (1) {
        if (turn == 0) {
            /* user's move */
            printf("Your move (X).\n");
            get_move_from_user(board, n, &r, &c);
            place(board, r, c, user);

            print_board(board, n);
            snprintf(msg, sizeof(msg), "User (X) moved to %d,%d", r + 1, c + 1);
            log_board(board, n, msg);

            if (check_win(board, n, user)) {
                printf("You (X) win!\n");
                log_board(board, n, "Result: User (X) wins");
                break;
            }
            /* check draw right after user's move to avoid computer trying to move on full board */
            if (check_draw(board, n)) {
                printf("Game is a draw.\n");
                log_board(board, n, "Result: Draw");
                break;
            }
        } else {
            /* computer move */
            printf("Computer (O) is thinking...\n");
            get_random_move(board, n, &r, &c);
            if (r == -1) {
                /* no move left */
                printf("Game is a draw.\n");
                log_board(board, n, "Result: Draw");
                break;
            }
            place(board, r, c, comp);

            print_board(board, n);
            snprintf(msg, sizeof(msg), "Computer (O) moved to %d,%d", r + 1, c + 1);
            log_board(board, n, msg);

            if (check_win(board, n, comp)) {
                printf("Computer (O) wins!\n");
                log_board(board, n, "Result: Computer (O) wins");
                break;
            }
            if (check_draw(board, n)) {
                printf("Game is a draw.\n");
                log_board(board, n, "Result: Draw");
                break;
            }
        }

        /* alternate */
        turn = 1 - turn;
    }
}

/* three players: X, O, Z. user chooses which players are humans */
void mode_three_players(char **board, int n) {
    char symbols[3] = {'X', 'O', 'Z'};
    int human[3] = {1, 1, 1}; /* default all human, but ask user */
    char ch;

    printf("\nThree-player mode (X, O, Z).\n");
    for (int i = 0; i < 3; i++) {
        while (1) {
            printf("Will player %c be a human? (y/n): ", symbols[i]);
            if (scanf(" %c", &ch) != 1) { while (getchar() != '\n'); continue; }
            if (ch == 'y' || ch == 'Y') { human[i] = 1; break; }
            if (ch == 'n' || ch == 'N') { human[i] = 0; break; }
            printf("Enter y or n.\n");
        }
    }

    /* display roles */
    printf("Player roles:\n");
    for (int i = 0; i < 3; i++) {
        printf("%c - %s\n", symbols[i], human[i] ? "Human" : "Computer (random)");
    }

    int turn = 0; /* 0 -> X, 1 -> O, 2 -> Z */
    int r, c;
    char msg[128];

    print_board(board, n);
    log_board(board, n, "Start: Three players");

    while (1) {
        printf("\nPlayer %d (%c) turn - %s\n", turn + 1, symbols[turn], human[turn] ? "Human" : "Computer");
        if (human[turn]) {
            get_move_from_user(board, n, &r, &c);
            place(board, r, c, symbols[turn]);
            snprintf(msg, sizeof(msg), "Player %d (%c) human moved to %d,%d", turn + 1, symbols[turn], r + 1, c + 1);
            print_board(board, n);
            log_board(board, n, msg);
        } else {
            get_random_move(board, n, &r, &c);
            if (r == -1) {
                printf("No moves left. Draw.\n");
                log_board(board, n, "Result: Draw");
                break;
            }
            place(board, r, c, symbols[turn]);
            snprintf(msg, sizeof(msg), "Player %d (%c) computer moved to %d,%d", turn + 1, symbols[turn], r + 1, c + 1);
            print_board(board, n);
            log_board(board, n, msg);
        }

        /* check win or draw immediately */
        if (check_win(board, n, symbols[turn])) {
            printf("Player %d (%c) wins!\n", turn + 1, symbols[turn]);
            snprintf(msg, sizeof(msg), "Result: Player %d (%c) wins", turn + 1, symbols[turn]);
            log_board(board, n, msg);
            break;
        }
        if (check_draw(board, n)) {
            printf("Game is a draw.\n");
            log_board(board, n, "Result: Draw");
            break;
        }

        /* next in cycle */
        turn = (turn + 1) % 3;
    }
}
