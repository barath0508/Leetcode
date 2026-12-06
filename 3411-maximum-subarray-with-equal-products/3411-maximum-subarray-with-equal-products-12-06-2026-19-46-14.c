#include <stdint.h>

int gcd(int a, int b) {
    while (b != 0) {
        int temp = a % b;
        a = b;
        b = temp;
    }
    return a;
}

int maxLength(int* nums, int numsSize) {
    int ans = 0;

    for (int i = 0; i < numsSize; i++) {
        unsigned long long product = 1;
        int g = 0;
        unsigned long long l = 1;

        for (int j = i; j < numsSize; j++) {
            int x = nums[j];

            product *= (unsigned long long)x;

            g = gcd(g, x);
            l = l * (unsigned long long)x / (unsigned long long)gcd((int)l, x);

            if (product == g * l) {
                int length = j - i + 1;
                if (length > ans) {
                    ans = length;
                }
            }
        }
    }

    return ans;
}