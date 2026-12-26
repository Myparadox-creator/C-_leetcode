class Solution {
public:
    int removeDuplicates(vector<int>& nums) {

        vector<int> temp;

        for (int i = 0; i < nums.size(); i++) {

            int count = 0;

            // Count occurrences of current element
            for (int j = 0; j <= i; j++) {

                if (nums[j] == nums[i]) {
                    count++;
                }
            }

            // Keep at most two occurrences
            if (count <= 2) {
                temp.push_back(nums[i]);
            }
        }

        // Copy elements back into original array
        for (int i = 0; i < temp.size(); i++) {
            nums[i] = temp[i];
        }

        return temp.size();
    }
};