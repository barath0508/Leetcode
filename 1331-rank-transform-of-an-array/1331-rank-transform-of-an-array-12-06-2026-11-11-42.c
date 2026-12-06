int cmp(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;

    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

int* arrayRankTransform(int* arr, int arrSize, int* returnSize) {
    *returnSize = arrSize;

    int *ans = (int *)malloc(sizeof(int) * arrSize);
    if (arrSize == 0) {
        return ans;
    }

    // Copy values and sort them
    int *sorted = (int *)malloc(sizeof(int) * arrSize);

    for (int i = 0; i < arrSize; i++) {
        sorted[i] = arr[i];
    }

    qsort(sorted, arrSize, sizeof(int), cmp);

    // Build a map from value to rank
    // Values can be from -1e9 to 1e9, so use a hash map.
    // Since LeetCode C does not provide unordered_map directly,
    // use coordinate compression with sorting + binary search.

    // Remove duplicates
    int *unique = (int *)malloc(sizeof(int) * arrSize);
    int uniqueCount = 0;

    for (int i = 0; i < arrSize; i++) {
        if (i == 0 || sorted[i] != sorted[i - 1]) {
            unique[uniqueCount++] = sorted[i];
        }
    }

    // Assign rank to each unique value
    // Rank of unique[i] is i + 1

    // For each original value, binary search its position in unique[]
    for (int i = 0; i < arrSize; i++) {
        int target = arr[i];

        int left = 0, right = uniqueCount - 1;

        while (left < right) {
            int mid = left + (right - left) / 2;

            if (unique[mid] < target) {
                left = mid + 1;
            } else {
                right = mid;
            }
        }

        ans[i] = left + 1;
    }

    free(sorted);
    free(unique);

    return ans;
}