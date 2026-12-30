import java.util.HashMap;
import java.util.Map;

class Solution {
    public String kthDistinct(String[] arr, int k) {
        Map<String, Integer> freq = new HashMap<>();

        for (String word : arr)
            freq.merge(word, 1, Integer::sum);

        for (String word : arr) {
            if (freq.get(word) == 1 && --k == 0)
                return word;
        }

        return "";
    }
}
