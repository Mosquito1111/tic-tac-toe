
#include <stdio.h>
#include <string.h>
#include "board.h"
#include "ai.h"

static int fails = 0;
#define CHECK(cond, msg) do { \
    if (cond) { printf("PASS  %s\n", msg); } \
    else { printf("FAIL  %s\n", msg); fails++; } \
} while (0)

/* Can HUMAN ever win when AI answers with best_move? */
static int human_can_win(int b[3][3], int turn)
{
    int i, j;
    if (is_win(b, HUMAN)) return 1;
    if (is_win(b, AI))    return 0;
    if (is_full(b))       return 0;

    if (turn == HUMAN) {
        for (i = 0; i < 3; i++)
            for (j = 0; j < 3; j++)
                if (b[i][j] == EMPTY) {
                    b[i][j] = HUMAN;
                    if (human_can_win(b, AI)) { b[i][j] = EMPTY; return 1; }
                    b[i][j] = EMPTY;
                }
    } else {
        int copy[3][3];
        int pr = -1, pc = -1, r;
        memcpy(copy, b, sizeof copy);
        best_move(b);
        for (i = 0; i < 3; i++)
            for (j = 0; j < 3; j++)
                if (copy[i][j] == EMPTY && b[i][j] == AI) { pr = i; pc = j; }
        if (pr == -1) return 0;
        r = human_can_win(b, HUMAN);
        b[pr][pc] = EMPTY;
        return r;
    }
    return 0;
}

int main(void)
{
    int b[3][3];
    int full[3][3] = {
        {HUMAN, AI, HUMAN},
        {HUMAN, AI, AI},
        {AI, HUMAN, HUMAN}
    };
    int before[3][3];

    /* 1. AI has two in a row: must take the win */
    memset(b, 0, sizeof b);
    b[0][0] = AI; b[0][1] = AI;
    best_move(b);
    CHECK(b[0][2] == AI, "AI takes immediate win");

    /* 2. Legal position: HUMAN has two in a row, AI must block */
    memset(b, 0, sizeof b);
    b[0][0] = HUMAN; b[0][1] = HUMAN;
    b[1][1] = AI;
    best_move(b);
    CHECK(b[0][2] == AI, "AI blocks human line (legal position)");
    CHECK(human_can_win(b, HUMAN) == 0, "human cannot win after the block");

    /* 3. Full board: no change, no out-of-bounds */
    memcpy(b, full, sizeof full);
    memcpy(before, full, sizeof full);
    best_move(b);
    CHECK(memcmp(b, before, sizeof b) == 0, "full board left untouched");

    /* 4. Exhaustive: human moves first, can never win */
    memset(b, 0, sizeof b);
    CHECK(human_can_win(b, HUMAN) == 0, "human cannot win (human first)");

    /* 5. Exhaustive: AI moves first, human can never win */
    memset(b, 0, sizeof b);
    best_move(b);
    CHECK(human_can_win(b, HUMAN) == 0, "human cannot win (AI first)");

    printf("\n%s\n", fails ? "SOME TESTS FAILED" : "ALL TESTS PASSED");
    return fails != 0;
}
