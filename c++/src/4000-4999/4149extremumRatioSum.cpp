// 给你一个整数数组 nums。

// 对于一个 子数组，记：

// mn 为该子数组的 最小值。
// mx 为该子数组的 最大值。
// 子数组的 极值比 定义为 mn / mx，其中除法结果 向下取整。例如，2 / 5 = 0，4 / 4 = 1。

// 返回 nums 的所有子数组的 极值比 之和。

// 子数组 是数组中一段连续且非空的元素序列。

 

// 示例 1：

// 输入： nums = [2,2,5]

// 输出： 4

// 解释：

// 子数组	元素	最小值	最大值	极值比
// nums[0..0]	[2]	2	2	2 / 2 = 1
// nums[0..1]	[2, 2]	2	2	2 / 2 = 1
// nums[0..2]	[2, 2, 5]	2	5	2 / 5 = 0
// nums[1..1]	[2]	2	2	2 / 2 = 1
// nums[1..2]	[2, 5]	2	5	2 / 5 = 0
// nums[2..2]	[5]	5	5	5 / 5 = 1
// 这 6 个子数组的极值比之和为 1 + 1 + 0 + 1 + 0 + 1 = 4。

// 示例 2：

// 输入： nums = [4,8]

// 输出： 2

// 解释：

// 子数组	元素	最小值	最大值	极值比
// nums[0..0]	[4]	4	4	4 / 4 = 1
// nums[0..1]	[4, 8]	4	8	4 / 8 = 0
// nums[1..1]	[8]	8	8	8 / 8 = 1
// 这 3 个子数组的极值比之和为 1 + 0 + 1 = 2。

// 示例 3：

// 输入： nums = [1]

// 输出： 1

// 解释：

// 唯一的子数组是 [1]，其极值比为 1 / 1 = 1。因此，答案为 1。

 

// 提示：

// 1 <= nums.length <= 105
// 1 <= nums[i] <= 109


#include "lc_pub.h"

class Solution {
public:
    long long extremumRatioSum(vector<int>& nums) {
        long long ans=1;
        int n=nums.size(),pre=0;
        for (int i=1;i<n;i++) {
            if (nums[i]==nums[pre]) {
                ans+=i-pre+1;
            }
            else {
                pre=i;
                ans++;
            }
        }
        return ans;
    }
};

    
int main()
{
    cout<<"test let us start! %s" << __cplusplus <<std::endl;
    vector<int> nums = {2,100,2};
    auto items=parseGrid("[[2,4],[3,2],[4,1],[6,4],[12,4]]");
    Solution so;
    cout<<so.extremumRatioSum(nums)<<endl;

    return 0;
}
