// 给你一个整数数组 nums。

// 每次操作，你可以从当前数组中任选一个长度 至少为 2 的 子数组，并将其删除。该操作的代价为所选子数组的 首尾 元素之和。

// 每次操作后，将剩余元素按原有顺序拼接起来。

// 返回删除 整个 数组所需的 最小 总代价。

// 子数组 是数组中一段连续且 非空 的元素序列。

 

// 示例 1：

// 输入： nums = [2,-7,3,-5]

// 输出： -7

// 解释：

// 删除 [-7, 3]，代价为 -7 + 3 = -4。数组变为 [2, -5]。
// 删除 [2, -5]，代价为 2 + (-5) = -3。
// 总代价为 -4 + (-3) = -7。
// 示例 2：

// 输入： nums = [4,0,-5,2]

// 输出： 1

// 解释：

// 删除 [0, -5]，代价为 0 + (-5) = -5。数组变为 [4, 2]。
// 删除 [4, 2]，代价为 4 + 2 = 6。
// 总代价为 -5 + 6 = 1。
// 示例 3：

// 输入： nums = [7,-8,1]

// 输出： 8

// 解释：

// 要删除整个数组，必须在一次操作中删除全部三个元素。如果只删除两个元素，剩下的一个元素将无法删除。
// 删除 [7, -8, 1] 的代价为 7 + 1 = 8。
 

// 提示：

// 2 <= nums.length <= 105
// -109 <= nums[i] <= 109


#include "lc_pub.h"

class Solution {
public:
    long long minCost(vector<int>& nums) {
        int n=nums.size();
        long long ne=0,mx=INT_MIN,s=0;
        long long mn=INT_MAX;
        for (int i=1;i<n-1;i++) {
            if (nums[i]<0) {
                ne++;
                s+=nums[i];
                mx=max(mx,(long long)nums[i]);
            }
            else {
                mn = min(mn, (long long)nums[i]);
            }
        }
        int ans=nums[0]+nums[n-1];
        if (ne%2==0) {
            return ans+s;
        }
        if (s+mn<s-mx) {
            return ans+s+mn;
        }
        return ans+s-mx;
    }
};

    
int main()
{
    cout<<"test let us start! %s" << __cplusplus <<std::endl;
    vector<int> nums = {10,-14,-18,-5,1,21};
    auto items=parseGrid("[[2,4],[3,2],[4,1],[6,4],[12,4]]");
    Solution so;
    cout<<so.minCost(nums)<<endl;

    return 0;
}
