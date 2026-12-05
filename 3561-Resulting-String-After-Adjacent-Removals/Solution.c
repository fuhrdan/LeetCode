#include <stdlib.h>
#include <string.h>

/* LeetCode 3561: caller owns the returned buffer. */
char* resultingString(char* s) {
    size_t length = strlen(s);
    char* stack = (char*)malloc(length + 1);
    if (stack == NULL) {
        return NULL;
    }

    size_t top = 0;
    for (size_t i = 0; i < length; i++) {
        char current = s[i];
        if (top > 0) {
            int distance = abs((int)stack[top - 1] - (int)current);
            if (distance == 1 || distance == 25) {
                top--;
                continue;
            }
        }
        stack[top++] = current;
    }

    stack[top] = '\0';
    return stack;
}
