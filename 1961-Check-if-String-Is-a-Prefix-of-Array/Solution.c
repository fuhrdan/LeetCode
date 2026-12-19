#include <stdbool.h>

bool isPrefixString(char* s, char** words, int wordsSize) {
    int pos = 0;

    for (int i = 0; i < wordsSize; i++) {
        for (int j = 0; words[i][j] != '\0'; j++) {
            if (s[pos] == '\0' ||
                s[pos] != words[i][j]) {
                return false;
            }

            pos++;
        }

        if (s[pos] == '\0') {
            return true;
        }
    }

    return false;
}
