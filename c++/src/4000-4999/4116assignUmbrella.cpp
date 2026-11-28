// 给你一个长度为 n 的 二进制数组 rain，其中 rain[i] == 1 表示第 i 天下雨，rain[i] == 0 表示第 i 天不下雨。

// Alice 和 Bob 在这 n 天里共用 一把伞。在每一天 i：

// 对于 0 <= i < n - 1，如果 rain[i] == rain[i + 1] == 1，则 Alice 在第 i 天需要伞。
// 如果 rain[i] == 1，则 Bob 需要伞。
// 他们之中 至多一人 可以得到伞。
// 如果只有一个人需要伞，则由这个人得到伞。
// 如果 两人 都需要伞，则伞归目前为止得到伞次数 较少 的人。如果次数 相同，则伞归 Alice。
// 如果两人都不需要伞，则没有人得到伞。
// 一个人的计数只有在其得到伞的那一天才会 增加。初始时，两人的计数均为 0。

// 返回一个长度为 n 的字符串数组 answer，其中 answer[i] 为 "Alice"、"Bob" 或 "None"，表示第 i 天得到伞的人。

// 二进制数组 是只包含 0 和 1 的数组。
 

// 示例 1：

// 输入： rain = [1,1,0,1,1]

// 输出： ["Alice","Bob","None","Alice","Bob"]

// 解释：

// 第 0 天：rain[0] == 1 且 rain[1] == 1，所以两人都需要伞。计数相同，所以 Alice 得到伞。
// 第 1 天：rain[1] == 1，所以 Bob 需要伞，但 rain[2] == 0，所以 Alice 不需要伞。因此 Bob 得到伞。
// 第 2 天：没有下雨，所以没有人得到伞。
// 第 3 天：rain[3] == 1 且 rain[4] == 1，所以两人都需要伞。计数均为 1，相同，所以 Alice 得到伞。
// 第 4 天：最后一天，所以只有 Bob 需要伞，由他得到伞。
// 因此，answer = ["Alice", "Bob", "None", "Alice", "Bob"]。
// 示例 2：

// 输入： rain = [0,1,0,1]

// 输出： ["None","Bob","None","Bob"]

// 解释：

// 从未出现连续两天下雨的情况，所以 Alice 从不需要伞。
// Bob 在第 1 天和第 3 天得到伞，第 0 天和第 2 天没有人得到伞。
// 因此，answer = ["None", "Bob", "None", "Bob"]。
 

// 提示：

// 1 <= n == rain.length <= 100
// rain[i] 为 0 或 1。


#include "lc_pub.h"

class Solution {
public:
    vector<string> assignUmbrella(vector<int>& rain) {
        int n=rain.size();
        vector<string> ans(n, "");
        int c1=0,c2=0;
        for (int i=0;i<n;i++) {
            if (rain[i]==0) {
                ans[i]="None";
                continue;
            }
            if (i<n-1&&rain[i+1]) {
                if (c1>c2) {
                    ans[i]="Bob";
                    c2++;
                }
                else {
                    ans[i]="Alice";
                    c1++;
                }
            }
            else {
                ans[i]="Bob";
                c2++;
            }
        }
        return ans;
    }
};

    
int main()
{
    cout<<"test let us start! %s" << __cplusplus <<std::endl;
    vector<int> nums = {1,1,0,1,1};
    auto items=parseGrid("[[2,4],[3,2],[4,1],[6,4],[12,4]]");
    Solution so;
    cout<<so.assignUmbrella(nums)<<endl;

    return 0;
}
