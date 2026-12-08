// LeetCode 15: 3Sum
#include <stdlib.h>

static int compareIntegers(const void* a, const void* b) {
    int x = *(const int*)a;
    int y = *(const int*)b;
    return (x > y) - (x < y);
}

int** threeSum(int* nums, int numsSize, int* returnSize,
               int** returnColumnSizes) {
    int capacity = 16;
    int count = 0;
    int** answer = (int**)malloc((size_t)capacity * sizeof(int*));
    int* columnSizes = (int*)malloc((size_t)capacity * sizeof(int));

    *returnSize = 0;
    *returnColumnSizes = NULL;

    if (answer == NULL || columnSizes == NULL) {
        free(answer);
        free(columnSizes);
        return NULL;
    }

    qsort(nums, (size_t)numsSize, sizeof(int), compareIntegers);

    for (int i = 0; i < numsSize - 2; i++) {
        if (i > 0 && nums[i] == nums[i - 1]) {
            continue;
        }
        if (nums[i] > 0) {
            break;
        }

        int left = i + 1;
        int right = numsSize - 1;

        while (left < right) {
            long long sum = (long long)nums[i] + nums[left] + nums[right];

            if (sum < 0) {
                left++;
            } else if (sum > 0) {
                right--;
            } else {
                if (count == capacity) {
                    int newCapacity = capacity * 2;
                    int** newAnswer = (int**)realloc(
                        answer, (size_t)newCapacity * sizeof(int*));
                    if (newAnswer == NULL) {
                        for (int k = 0; k < count; k++) free(answer[k]);
                        free(answer);
                        free(columnSizes);
                        return NULL;
                    }
                    answer = newAnswer;

                    int* newColumnSizes = (int*)realloc(
                        columnSizes, (size_t)newCapacity * sizeof(int));
                    if (newColumnSizes == NULL) {
                        for (int k = 0; k < count; k++) free(answer[k]);
                        free(answer);
                        free(columnSizes);
                        return NULL;
                    }
                    columnSizes = newColumnSizes;
                    capacity = newCapacity;
                }

                answer[count] = (int*)malloc(3 * sizeof(int));
                if (answer[count] == NULL) {
                    for (int k = 0; k < count; k++) free(answer[k]);
                    free(answer);
                    free(columnSizes);
                    return NULL;
                }

                answer[count][0] = nums[i];
                answer[count][1] = nums[left];
                answer[count][2] = nums[right];
                columnSizes[count] = 3;
                count++;

                left++;
                right--;

                while (left < right && nums[left] == nums[left - 1]) left++;
                while (left < right && nums[right] == nums[right + 1]) right--;
            }
        }
    }

    *returnSize = count;
    *returnColumnSizes = columnSizes;
    return answer;
}
