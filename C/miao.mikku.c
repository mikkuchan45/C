#include <stdio.h>

int main() {
    int value;
    int ans = 0;

    for (int r = 1; r <= 5; r++) {
        for (int c = 1; c <= 5; c++) {
            scanf("%d", &value);
            if (value == 1) {
                int row = r - 3;
                if (row< 0) {
                    row = -row;
                }

                int col = c - 3;
                if (col< 0) {
                    col = -col;
                }

                ans = row+ col;
            }
        }
    }

    printf("%d\n", ans);
    return 0;
}
