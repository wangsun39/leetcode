// 给你一个长度为 n 的整数数组 nums。

// 将 每个 nums[i] 替换为区间 [1, nums[i]]（含两端）内的任意整数。

// 如果一个数组中任意一对 相邻 元素的 绝对差 都 至多 为 1，则称该数组为 好数组。长度为 1 的数组一定是好数组。

// 返回可以得到的 不同 好数组的数目。

// 由于答案可能很大，请返回答案对 109 + 7 取模 的结果。

 

// 示例 1：

// 输入： nums = [1,100,3]

// 输出： 5

// 解释：

// 好数组有 [1, 1, 1]、[1, 1, 2]、[1, 2, 1]、[1, 2, 2] 和 [1, 2, 3]。因此，答案为 5。

// 示例 2：

// 输入： nums = [100,1,2]

// 输出： 4

// 解释：

// 好数组有 [1, 1, 1]、[1, 1, 2]、[2, 1, 1] 和 [2, 1, 2]。因此，答案为 4。

// 示例 3：

// 输入： nums = [2,100,2]

// 输出： 9

// 解释：

// 好数组有 [1, 1, 1]、[1, 1, 2]、[1, 2, 1]、[1, 2, 2]、[2, 1, 1]、[2, 1, 2]、[2, 2, 1]、[2, 2, 2] 和 [2, 3, 2]。因此，答案为 9。

 

// 提示：

// 1 <= n == nums.length <= 105
// 1 <= nums[i] <= 100


#include "lc_pub.h"

long long dp[100002][102];
int MOD=1e9+7;
class Solution {
public:
    int countGoodArrays(vector<int>& nums) {
        int n=nums.size();
        for (int i=0;i<=n;i++) memset(dp[i],0,sizeof(dp[0]));
        for (int i=1;i<=nums[0];i++) dp[0][i]=1;
        for (int i=1;i<n;i++) {
            for (int j=1;j<=nums[i];j++) {
                dp[i][j]=(dp[i-1][j-1]+dp[i-1][j]+dp[i-1][j+1])%MOD;
                // cout<<i<<j<<dp[i][j]<<endl;
            }
        }
        long long ans=0;
        for (int i=1;i<=nums[n-1];i++) {
            ans+=dp[n-1][i];
        }
        return ans%MOD;
    }
};

    
int main()
{
    cout<<"test let us start! %s" << __cplusplus <<std::endl;
    vector<int> nums = {2,100,2};
    auto items=parseGrid("[[2,4],[3,2],[4,1],[6,4],[12,4]]");
    Solution so;
    cout<<so.countGoodArrays(nums)<<endl;

    return 0;
}
