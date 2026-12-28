class Solution {
    public int minLights(int[] lights) {
        int n = lights.length;
        int[] ends = new int[n];

        for (int i = 0; i < n; ++i) {
            if (lights[i] == 0)
                continue;

            int left = Math.max(0, i - lights[i]);
            int right = Math.min(n, i + lights[i] + 1);
            ends[left] = Math.max(ends[left], right);
        }

        int answer = 0;
        int reach = 0;
        for (int i = 0; i < n; ++i) {
            reach = Math.max(reach, ends[i]);
            if (i >= reach) {
                ++answer;
                reach = Math.min(n, i + 3);
            }
        }

        return answer;
    }
}
