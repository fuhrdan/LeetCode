class Solution {
    public int[] arrayChange(int[] nums, int[][] operations) {
        // Store index + 1 so zero can represent an absent value.
        int[] position = new int[1_000_001];
        for (int i = 0; i < nums.length; i++) {
            position[nums[i]] = i + 1;
        }

        for (int[] operation : operations) {
            int oldValue = operation[0];
            int newValue = operation[1];
            int storedIndex = position[oldValue];

            nums[storedIndex - 1] = newValue;
            position[oldValue] = 0;
            position[newValue] = storedIndex;
        }
        return nums;
    }
}
