#include <stdio.h>
// sudoku với một số ô có sẵn

int S[9][9];

void ghinhan() {
    for (int x = 0; x < 9; x++) {
        for (int y = 0; y < 9; y++) {
            printf("%d ", S[x][y]);
        }
        printf("\n");
    }
}
int check(int row, int col, int val) {
    for (int i = 0; i < 9; i++) {
        if (S[row][i] == val) return 0;
        if (S[i][col] == val) return 0;
    }

    // Trùng ô 3x3
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (S[i + startRow][j + startCol] == val) return 0;
        }
    }
    return 1;
}

void Try(int row, int col) {
    if (row == 9) {
        return;
    }
    int next_row = (col == 8) ? (row + 1) : row;
    int next_col = (col + 1) % 9;

    if (S[row][col] != 0) {
        Try(next_row, next_col);
        return;
    }
    
    for (int val = 1; val <= 9; val ++) {
        if (check (row, col, val)) {
            S[row][col] = val;
            if (row * col == 64) ghinhan();
            else Try(next_row, next_col);
            S[row][col] = 0;
        }
    }
}

int main() {
    for (int x = 0; x < 9; x++) {
        for (int y = 0; y < 9; y++) {
            scanf("%d", &S[x][y]);
        }
    }

    Try(0, 0);
    return 0;
}

/* 
5 0 0 0 7 0 0 8 4
0 0 9 0 0 1 2 0 0
0 0 0 5 0 9 0 0 0
0 0 0 0 0 0 0 0 0
0 1 0 0 9 6 0 4 0 
7 5 3 0 0 0 1 0 0
0 7 4 0 0 0 0 0 0 
0 0 0 0 0 3 0 2 0
9 0 0 0 0 0 3 0 0
*/