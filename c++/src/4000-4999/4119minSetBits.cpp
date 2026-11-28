// 给你一个长度为 n 的整数数组 nums 和一个整数 k。

// 令 x1, x2, ..., xn-k+1 按从左到右的顺序，依次表示 nums 中每个长度为 k 的 子数组 的 按位与 结果。

// 如果对于每个 1 <= i <= n - k + 1，都有 (y & xi) != 0，则称正整数 y 是 有效的。

// 返回所有 有效 整数 y 中 置位 数量的 最小值。如果不存在有效的整数，返回 -1。

// 置位 是指一个数的二进制表示中值为 1 的位。

// 子数组 是数组中连续的 非空 元素序列。

 

// 示例 1：

// 输入： nums = [6,7,3], k = 2

// 输出： 1

// 解释：

// 长度为 k = 2 的两个子数组为 [6, 7] 和 [7, 3]。
// 它们的按位与结果为 x1 = 6 & 7 = 6 和 x2 = 7 & 3 = 3。
// y = 2 是有效的，因为 2 & 6 = 2 且 2 & 3 = 2，均不为零。
// y = 2 有 1 个置位（"010"），因此答案为 1。
// 示例 2：

// 输入： nums = [3,5,12], k = 1

// 输出： 2

// 解释：

// 由于 k = 1，每个子数组只有一个元素，因此 x1 = 3，x2 = 5，x3 = 12。
// y = 9 是有效的，因为 9 & 3 = 1，9 & 5 = 1，且 9 & 12 = 8，均不为零。
// y = 9 有 2 个置位（"1001"），因此答案为 2。
// 示例 3：

// 输入： nums = [2,1], k = 2

// 输出： -1

// 解释：

// 长度为 k = 2 的唯一子数组为 [2, 1]，其按位与结果为 x1 = 2 & 1 = 0。
// 由于 x1 = 0，不存在有效的 y。因此，答案为 -1。
 

// 提示：

// 1 <= n == nums.length <= 105
// 1 <= k <= n
// 0 <= nums[i] <= 105


#include "lc_pub.h"

class Solution {
public:
    int minSetBits(vector<int>& nums, int k) {
        int mx=ranges::max(nums);
        int n=nums.size(),m=__lg(mx)+1;
        int mask=(1<<m)-1;
        vector<int> x(n-k+1,0);
        vector<int>cnt(m,0);
        
        // SOS DP
        vector<int>dp(mask+1,0);  // dp[y]  从2进制集合视角 y表示一个数字，y是否包含某个 x[i]

        // 计算 x[i]
        int v=nums[0];
        for (int i=0;i<k;i++) {
            for (int j=0;j<m;j++) {
                if (nums[i]&(1<<j)) cnt[j]++;
            }
            v&=nums[i];
            dp[v]=1;
        }
        if (v==0) return -1;
        x[0]=v;
        for (int i=k;i<n;i++) {
            v=0;
            for (int j=0;j<m;j++) {
                if (nums[i]&(1<<j)) cnt[j]++;
                if (nums[i-k]&(1<<j)) cnt[j]--;
                if (cnt[j]==k) v|=(1<<j);
            }
            if (v==0) return -1;
            x[i-k+1]=v;
            dp[v]=1;
        }

        // 计算 dp
        for (int i=0;i<=mask;i++) {
            for (int j=0;j<m;j++) {
                if (i&(1<<j)) {
                    dp[i]|=dp[i^(1<<j)];
                }
            }
        }

        // 枚举y
        int ans=m;
        for (int y=0;y<=mask;y++) {
            int z=mask^y;  // y 的补集
            if (z<=mask&&!dp[z])  {// z 不包含任何 x[i]， 表示 y 与每个x[i]都有交集
                ans=min(ans, __builtin_popcount(y));
            }
        }
        return ans;
    }
};

    
int main()
{
    cout<<"test let us start! %s" << __cplusplus <<std::endl;
    vector<int> nums = {39,10,83,28,37,13,83,47,68};
    auto items=parseGrid("[[2,4],[3,2],[4,1],[6,4],[12,4]]");
    Solution so;
    cout<<so.minSetBits(nums,2)<<endl;

    return 0;
}
