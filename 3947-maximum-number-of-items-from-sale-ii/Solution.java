import java.util.Arrays;

class Solution {
    public int maximumSaleItems(int[][] items, int budget) {
        int maxFactor = 0;
        int minPrice = Integer.MAX_VALUE;
        for (int[] item : items) {
            maxFactor = Math.max(maxFactor, item[0]);
            minPrice = Math.min(minPrice, item[1]);
        }

        int[] freq = new int[maxFactor + 1];
        int[] multiples = new int[maxFactor + 1];
        for (int[] item : items) freq[item[0]]++;

        for (int f = 1; f <= maxFactor; f++) {
            if (freq[f] == 0) continue;
            for (int multiple = f; multiple <= maxFactor; multiple += f) {
                multiples[f] += freq[multiple];
            }
        }

        Arrays.sort(items, (a, b) -> Integer.compare(a[1], b[1]));

        long remaining = budget;
        long answer = 0;
        for (int[] item : items) {
            long price = item[1];
            if (price >= 2L * minPrice) break;

            long giftCapacity = (long) multiples[item[0]] - 1;
            long take = Math.min(giftCapacity, remaining / price);
            answer += 2 * take;
            remaining -= take * price;
        }

        answer += remaining / minPrice;
        return (int) answer;
    }
}
