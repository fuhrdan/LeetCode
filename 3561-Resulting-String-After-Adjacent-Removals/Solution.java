class Solution {
    public String resultingString(String s) {
        char[] stack = new char[s.length()];
        int size = 0;

        for (int i = 0; i < s.length(); i++) {
            char current = s.charAt(i);
            if (size > 0) {
                int distance = Math.abs(stack[size - 1] - current);
                if (distance == 1 || distance == 25) {
                    size--;
                    continue;
                }
            }
            stack[size++] = current;
        }

        return new String(stack, 0, size);
    }
}
