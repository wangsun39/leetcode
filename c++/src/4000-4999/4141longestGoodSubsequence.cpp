// 给你一个整数数组 nums。

// 如果 nums 的一个 子序列 中每一对 相邻 元素之间的 绝对 差值都是一个 质数 ，那么称它为 好的 。

// 换句话说，如果一个子序列是 [nums[i1], nums[i2], ..., nums[ik]]，其中 i1 < i2 < ... < ik，那么对于每个 2 <= j <= k，abs(nums[ij] - nums[ij-1]) 必须是质数。

// 仅包含单个元素的子序列总是被认为是好子序列。

// 返回 nums 的 最长好子序列 的长度。

// 注意：

// 子序列 是指从另一个数组中删除一些或不删除元素，且不改变其余元素顺序而衍生出来的数组。
// 质数 是指大于 1 的自然数，且只有 1 和它自身两个因数。
// 这里，abs(x - y) 表示 x 与 y 之间的绝对差值。
 

// 示例 1：

// 输入： nums = [1,4,6,10]

// 输出： 3

// 解释：

// nums 的最长好子序列之一是 [1, 4, 6]。
// 相邻元素之间的绝对差值分别为 abs(4 - 1) = 3 和 abs(6 - 4) = 2。3 和 2 都是质数。
// 因此，答案为 3。
// 示例 2：

// 输入： nums = [1,4,10,9,6]

// 输出： 4

// 解释：

// nums 的最长好子序列之一是 [1, 4, 9, 6]。
// 相邻元素之间的绝对差值分别为 abs(4 - 1) = 3、abs(9 - 4) = 5 和 abs(6 - 9) = 3。它们全部都是质数。
// 因此，答案为 4。
 

// 提示：

// 2 <= nums.length <= 1000
// 1 <= nums[i] <= 107


#include "lc_pub.h"

const int MX = 10000001;
bool primes[MX];


auto init = [] {
    memset(primes, true, MX);
    primes[0] = primes[1] = false;
    for (int i = 2; i * i < MX; i++) {
        if (!primes[i]) continue;
        for (int j = i * i; j < MX; j += i) {
            primes[j] = false; // j 是质数 i 的倍数
        }
    }
    return 0;
}();

class Solution {
public:
    int longestGoodSubsequence(vector<int>& nums) {
        int n=nums.size();
        vector<int>dp(n,1);
        int ans=1;
        for (int i=1;i<n;i++) {
            for (int j=0;j<i;j++) {
                if (primes[abs(nums[i]-nums[j])]) {
                    dp[i]=max(dp[j]+1,dp[i]);
                }
            }
            ans=max(ans,dp[i]);
        }
        return ans;
    }
};

    
int main()
{
    cout<<"test let us start! %s" << __cplusplus <<std::endl;
    vector<int> nums = {5, 20, 11};
    auto items=parseGrid("[[2,4],[3,2],[4,1],[6,4],[12,4]]");
    Solution so;
    cout<<so.longestGoodSubsequence(nums)<<endl;

    return 0;
}
