impl Solution {
    pub fn array_change(mut nums: Vec<i32>, operations: Vec<Vec<i32>>) -> Vec<i32> {
        // Index + 1 permits zero to mean "not present".
        let mut position = vec![0i32; 1_000_001];
        for (index, &value) in nums.iter().enumerate() {
            position[value as usize] = (index + 1) as i32;
        }

        for operation in operations {
            let old_value = operation[0] as usize;
            let new_value = operation[1] as usize;
            let stored_index = position[old_value];

            nums[(stored_index - 1) as usize] = new_value as i32;
            position[old_value] = 0;
            position[new_value] = stored_index;
        }
        nums
    }
}
