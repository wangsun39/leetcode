// 给你一个长度为 n 的整数数组 nums。

// 在一次操作中，你可以将 nums 中的任意一个元素 增加 1 或 减少 1。

// 每次操作后，nums 中的所有元素都必须保持为 正数（至少 为 1）。

// 如果存在一个下标 peak 满足 0 < peak < n - 1，并且：

// nums[0] < nums[1] < ... < nums[peak]
// nums[peak] > nums[peak + 1] > ... > nums[n - 1]
// 则称该数组为 山脉数组。

// 返回将 nums 变为山脉数组所需的 最少 操作次数。如果无法做到，返回 -1。

 

// 示例 1：

// 输入： nums = [2,2,3]

// 输出： 2

// 解释：

// 一种最优方案如下：

// 将 nums[1] 增加 1，并将 nums[2] 减少 1。
// 得到的数组为 [2, 3, 2]，这是一个 peak = 1 的山脉数组。
// 因此，总操作次数为 1 + 1 = 2。
// 示例 2：

// 输入： nums = [9,4,9]

// 输出： 6

// 解释：

// 一种最优方案如下：

// 将 nums[1] 增加 1，共执行六次。
// 得到的数组为 [9, 10, 9]，这是一个 peak = 1 的山脉数组。
// 因此，总操作次数为 6。
// 示例 3：

// 输入： nums = [5,7,7,4]

// 输出： 1

// 解释：

// 一种最优方案如下：

// 将 nums[1] 减少 1。
// 得到的数组为 [5, 6, 7, 4]，这是一个 peak = 2 的山脉数组。
// 因此，总操作次数为 1。
// 示例 4：

// 输入： nums = [1,2]

// 输出： -1

// 解释：

// 山脉数组必须有一个峰顶，且峰顶两侧各至少有一个元素。由于 n = 2，且操作不会改变数组的长度，因此无法构成山脉数组。

 

// 提示：

// 1 <= n == nums.length <= 1000
// 1 <= nums[i] <= 1000


#include "lc_pub.h"

class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n=nums.size();
        if (n<=2) return -1;
        int mx=ranges::max(nums)+n;
        int ans=INT_MAX;
        vector<vector<int>> dp(n, vector<int>(mx + 1, INT_MAX));
        vector<vector<int>> dp2(n, vector<int>(mx + 1, INT_MAX));

        for (int i=1;i<mx+1;i++) dp[0][i]=abs(nums[0]-i);
        for (int i=1;i<n-1;i++) {
            int pre=dp[i-1][i];  // 记录前缀到达 j-1 的最小值
            for (int j=i+1;j<=mx;j++) {
                // 上升段
                dp[i][j]=pre+abs(nums[i]-j);
                pre=min(pre,dp[i-1][j]);
            }
        }
        for (int i=1;i<mx+1;i++) dp2[n-1][i]=abs(nums[n-1]-i);
        for (int i=n-2;i>0;i--) {
            int j=n-i;
            int suf=dp2[i+1][j-1];  // 记录后缀到达 j-1 的最小值
            while (suf==INT_MAX) {
                j++;
                suf=min(suf, dp2[i+1][j-1]);
            }

            for (;j<=mx;j++) {
                // 下降段
                if (dp[i][j]!=INT_MAX) {
                    ans=min(ans, dp[i][j]+suf);
                }
                dp2[i][j]=suf+abs(nums[i]-j);
                suf=min(suf,dp2[i+1][j]);
            }
        }
        return ans;
    }
};

    
int main()
{
    cout<<"test let us start! %s" << __cplusplus <<std::endl;
    vector<int> nums = {6,5,1,1,8};
    auto items=parseGrid("[[2,4],[3,2],[4,1],[6,4],[12,4]]");
    Solution so;
    cout<<so.minOperations(nums)<<endl;

    return 0;
}
