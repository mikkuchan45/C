#include <stdio.h>
#include <string.h>

int main() {
    char s[105];
    if (scanf("%104s", s) != 1) {
        return 0;
    }

    int seen[26] = {0};
    int distinct_count = 0;

    for (size_t i = 0; i < strlen(s); i++) {
        int idx = s[i] - 'a';
        if (!seen[idx]) {
            seen[idx] = 1;
            distinct_count++;
        }
    }

    if (distinct_count % 2 == 0) {
        printf("CHAT WITH HER!\n");
    } else {
        printf("IGNORE HIM!\n");
    }

    return 0;
}
