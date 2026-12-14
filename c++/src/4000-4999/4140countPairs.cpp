// 给你一个长度为 n 的整数数组 nums 和一个整数 d。

// 如果下标对 (i, j) 满足以下条件，则称它是 有效 下标对：

// 0 <= i < j < n
// j - i >= d
// nums[i] 和 nums[j] 的数位和相等。
// 返回有效下标对的 数量。

 

// 示例 1：

// 输入： nums = [12,21,30,3], d = 1

// 输出： 6

// 解释：

// nums 中各元素的数位和依次为 [3, 3, 3, 3]。

// 如果下标对 (i, j) 对应的两个元素的数位和相等，且 j - i >= 1，则该下标对是有效下标对。

// 有效下标对如下：

// 当 i = 0 时，有 (0, 1)、(0, 2)、(0, 3)
// 当 i = 1 时，有 (1, 2)、(1, 3)
// 当 i = 2 时，有 (2, 3)
// 因此，答案为 6。

// 示例 2：

// 输入： nums = [13,23,5,31], d = 2

// 输出： 1

// 解释：

// nums 中各元素的数位和依次为 [4, 5, 5, 4]。

// 如果下标对 (i, j) 对应的两个元素的数位和相等，且 j - i >= 2，则该下标对是有效下标对。

// 唯一有效下标对是 (0, 3)。因此，答案为 1。

// 示例 3：

// 输入： nums = [5], d = 1

// 输出： 0

// 解释：

// 由于数组中只有一个元素，不存在满足 0 <= i < j < n 的下标对 (i, j)。

// 因此，答案为 0。

 

// 提示：

// 1 <= n == nums.length <= 105
// 1 <= nums[i] <= 109
// 1 <= d <= n


#include "lc_pub.h"

class Solution {
    public:
        long long countPairs(vector<int>& nums, int d) {
            int n=nums.size();
            unordered_map<int,vector<int>> pos;
            for (int i=0;i<n;i++) {
                int x=nums[i],y=0;
                while (x) {
                    y+=x%10;
                    x/=10;
                }
                pos[y].push_back(i);
            }
            long long ans=0;
            for (auto &[k,arr]: pos) {
                int m=arr.size();
                int j=0;
                for (int i=0;i<m;i++) {
                    while (j<m) {
                        if (arr[j]-arr[i]<d) j++;
                        else break;
                    }
                    if (j<m) ans+=m-j;
                }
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

    return 0;
}
