class Solution {
    public boolean isPrefixString(String s, String[] words) {
        int pos = 0;

        for (String word : words) {
            for (int j = 0; j < word.length(); j++) {
                if (pos == s.length() || s.charAt(pos) != word.charAt(j)) {
                    return false;
                }

                pos++;
            }

            if (pos == s.length()) {
                return true;
            }
        }

        return false;
    }
}
