long long appealSum(char* s) {
    int last[26] = {0};
    long long ending = 0;
    long long total = 0;

    for (int i = 0; s[i] != '\0'; i++) {
        int c = s[i] - 'a';
        int position = i + 1;

        ending += position - last[c];
        total += ending;

        last[c] = position;
    }

    return total;
}