// LeetCode 283: Move Zeroes
void moveZeroes(int* nums, int numsSize) {
    int nextPosition = 0;

    for (int i = 0; i < numsSize; i++) {
        if (nums[i] != 0) {
            nums[nextPosition] = nums[i];
            nextPosition++;
        }
    }

    while (nextPosition < numsSize) {
        nums[nextPosition] = 0;
        nextPosition++;
    }
}
