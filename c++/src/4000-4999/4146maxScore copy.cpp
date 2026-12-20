// 给你一个整数数组 nums。

// 如果一个 子数组 的第一个元素和最后一个元素 相等，且该值在子数组中 恰好出现两次，则称该子数组为 有效的。

// 返回 nums 中 有效子数组 的数量。

// 子数组 是数组中连续且 非空 的元素序列。

 

// 示例 1：

// 输入： nums = [1,2,1,2,1]

// 输出： 3

// 解释：

// 子数组 nums[0..2] = [1, 2, 1]，nums[1..3] = [2, 1, 2]，以及 nums[2..4] = [1, 2, 1] 是有效子数组。

// 示例 2：

// 输入： nums = [2,2,2]

// 输出： 2

// 解释：

// 子数组 nums[0..1] = [2, 2] 以及 nums[1..2] = [2, 2] 是有效子数组。

// 示例 3：

// 输入： nums = [1,2,3]

// 输出： 0

// 解释：

// 不存在有效子数组。

 

// 提示：

// 1 <= nums.length <= 105
// 1 <= nums[i] <= 109


#include "lc_pub.h"

class Solution {
public:
    int countSubarrays(vector<int>& nums) {
        int n=nums.size();
        unordered_map<int, vector<int>>pos;
        for (int i=0;i<n;i++) {
            pos[nums[i]].push_back(i);
        }
        int ans=0;
        for (auto &[k, v]: pos) {
            ans+=v.size()-1;
        }
        return ans;
    }
};

    
int main()
{
    cout<<"test let us start! %s" << __cplusplus <<std::endl;
    vector<vector<int>> events = {{9, 2, 1}, {8, 3, 1}, {2, 7, 1}, {9, 2, 1}};
    vector<vector<int>> transitionCost = {{0, 1, 6}, {1, 0, 6}, {6, 6, 0}};
    vector<int> decay = {4, 1, 1};
    auto items=parseGrid("[[2,4],[3,2],[4,1],[6,4],[12,4]]");
    Solution so;
    cout<<so.maxScore(events, transitionCost, decay)<<endl;

    return 0;
}
