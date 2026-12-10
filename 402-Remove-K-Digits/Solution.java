class Solution {
    public String removeKdigits(String num, int k) {
        char[] stack = new char[num.length()];
        int size = 0;

        for (int i = 0; i < num.length(); i++) {
            char digit = num.charAt(i);
            while (k > 0 && size > 0 && stack[size - 1] > digit) {
                size--;
                k--;
            }
            stack[size++] = digit;
        }

        // Remove from the right if the digits never forced enough pops.
        size -= k;

        int start = 0;
        while (start < size && stack[start] == '0') {
            start++;
        }

        return start == size ? "0" : new String(stack, start, size - start);
    }
}
