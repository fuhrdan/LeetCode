import java.util.ArrayList;
import java.util.List;

class Solution {
    public List<Integer> toggleLightBulbs(List<Integer> bulbs) {
        boolean[] on = new boolean[101];

        for (int b : bulbs) {
            on[b] = !on[b];
        }

        List<Integer> result = new ArrayList<>();
        for (int b = 1; b <= 100; ++b) {
            if (on[b]) {
                result.add(b);
            }
        }

        return result;
    }
}
