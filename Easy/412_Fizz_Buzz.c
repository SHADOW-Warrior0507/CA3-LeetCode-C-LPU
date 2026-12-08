// LeetCode 412: Fizz Buzz
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char** fizzBuzz(int n, int* returnSize) {
    char** answer = (char**)malloc((size_t)n * sizeof(char*));
    if (answer == NULL && n > 0) {
        *returnSize = 0;
        return NULL;
    }

    for (int i = 1; i <= n; i++) {
        answer[i - 1] = (char*)malloc(9 * sizeof(char));
        if (answer[i - 1] == NULL) {
            for (int j = 0; j < i - 1; j++) {
                free(answer[j]);
            }
            free(answer);
            *returnSize = 0;
            return NULL;
        }

        if (i % 3 == 0 && i % 5 == 0) {
            strcpy(answer[i - 1], "FizzBuzz");
        } else if (i % 3 == 0) {
            strcpy(answer[i - 1], "Fizz");
        } else if (i % 5 == 0) {
            strcpy(answer[i - 1], "Buzz");
        } else {
            sprintf(answer[i - 1], "%d", i);
        }
    }

    *returnSize = n;
    return answer;
}
