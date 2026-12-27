// 给你一个整数数组 nums。

// 返回 nums 的 子数组 a 的数目，其中 a 中所有元素的 按位与等于 gcd(a)。

// 子数组 是数组中一段连续的非空元素序列。若两个子数组的起始下标或结束下标不同，则它们 不同。

// gcd(a) 表示数组 a 中所有元素的 最大公约数。

 

// 示例 1：

// 输入： nums = [2,6,3]

// 输出： 4

// 解释：

// 以下子数组的按位与与最大公约数相等：

// 子数组	按位与	最大公约数
// [2]	2	2
// [6]	6	6
// [3]	3	3
// [2, 6]	2	2
// 因此，答案是 4。

// 示例 2：

// 输入： nums = [1,3,7]

// 输出： 5

// 解释：

// 以下子数组的按位与与最大公约数相等：

// 子数组	按位与	最大公约数
// [1]	1	1
// [3]	3	3
// [7]	7	7
// [1, 3]	1	1
// [1, 3, 7]	1	1
// 因此，答案是 5。

// 示例 3：

// 输入： nums = [4,4,4]

// 输出： 6

// 解释：

// 由于所有元素都相等，每个子数组的按位与和最大公约数都为 4。因此，答案是 6。

 

// 提示：

// 1 <= nums.length <= 105
// 1 <= nums[i] <= 109


#include "lc_pub.h"

class Solution {
public:
    long long countSubarrays(vector<int>& nums) {
        
    }
};

    
int main()
{
    cout<<"test let us start! %s" << __cplusplus <<std::endl;
    vector<int> nums = {2,100,2};
    auto items=parseGrid("[[2,4],[3,2],[4,1],[6,4],[12,4]]");
    Solution so;
    cout<<so.countSubarrays(nums)<<endl;

    return 0;
}
