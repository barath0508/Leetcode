int firstMatchingIndex(char* s) {
    int n = strlen(s);

    for (int i = 0; i < n; i++) {
        if (s[i] == s[n - i - 1]) {
            return i;
        }
    }

    return -1;
}