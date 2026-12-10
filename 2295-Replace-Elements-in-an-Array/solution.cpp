#include <vector>
using namespace std;

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        // Store index + 1; zero means the value is not currently in nums.
        vector<int> position(1000001, 0);
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            position[nums[i]] = i + 1;
        }

        for (const auto& op : operations) {
            int oldValue = op[0];
            int newValue = op[1];
            int storedIndex = position[oldValue];

            nums[storedIndex - 1] = newValue;
            position[oldValue] = 0;
            position[newValue] = storedIndex;
        }
        return nums;
    }
};
