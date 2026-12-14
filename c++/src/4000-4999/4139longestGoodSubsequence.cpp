// 给你一个整数数组 nums。

// 如果 nums 的一个 子序列 中每一对 相邻 元素在原数组中的 下标 差值都是一个 质数 ，那么称它是一个好子数组。

// 换句话说，如果一个子序列是 [nums[i1], nums[i2], ..., nums[ik]]，其中 i1 < i2 < ... < ik，那么对于每个 2 <= j <= k，ij - ij-1 必须是质数。

// 仅包含单个元素的子序列总是被认为是好子序列。

// 返回 nums 的 最长好子序列 的长度。

// 注意：

// 子序列 是指从另一个数组中删除一些或不删除元素，且不改变其余元素顺序而衍生出来的数组。
// 质数 是指大于 1 的自然数，且只有 1 和它自身两个因数。
 

// 示例 1：

// 输入： nums = [5,20,11]

// 输出： 2

// 解释：

// nums 的最长好子序列之一是 [5, 11]。
// 选中的元素下标分别为 0 和 2。
// 它们的下标差值为 2 - 0 = 2，这是一个质数。
// 因此，答案为 2。
// 示例 2：

// 输入： nums = [12,5,10,13,15,6]

// 输出： 3

// 解释：

// nums 的最长好子序列之一是 [12, 13, 6]。
// 选中的元素下标分别为 0、3 和 5。
// 相邻元素之间的下标差值分别为 3 - 0 = 3 和 5 - 3 = 2，两者均为质数。
// 因此，答案为 3。
 

// 提示：

// 2 <= nums.length <= 100
// 1 <= nums[i] <= 100


#include "lc_pub.h"

const int MX = 1000001;
bool primes[MX];


auto init = [] {
    memset(primes, true, MX);
    primes[1] = false;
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
        return (n+1)/2;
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
