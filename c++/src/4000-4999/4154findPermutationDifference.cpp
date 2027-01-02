// 给你两个长度相同的字符串 s 和 t，仅由小写英文字母组成，其中 t 是 s 的一个 字母异位词。

// 如果 s 的每个下标 i 都与 t 中 恰好一个 下标 j 配对，满足 s[i] == t[j]，且 t 的每个下标都 恰好使用一次，则称该配对是 有效的。

// 一个配对的排列差是所有配对 (i, j) 的 |i - j| 之和，其中 |i - j| 表示 i 和 j 的 绝对 差。

// 返回所有有效配对中 最小 的 排列差。

// 如果字符串 t 可以由字符串 s 重新排列字符得到，且每个原始字符都 恰好使用一次，则称 t 是 s 的 字母异位词。

 

// 示例 1：

// 输入： s = "abc", t = "bac"

// 输出： 2

// 解释：

// 每个字符恰好出现一次，因此只有一种配对方式：

// 字符	在 s 中的下标	在 t 中的下标	选择的配对	代价
// 'a'	0	1	(0, 1)	|0 - 1| = 1
// 'b'	1	0	(1, 0)	|1 - 0| = 1
// 'c'	2	2	(2, 2)	|2 - 2| = 0
// 排列差为 1 + 1 + 0 = 2。

// 示例 2：

// 输入： s = "aab", t = "aba"

// 输出： 2

// 解释：

// 字符 'a' 出现两次，因此它的两次出现有两种配对方式。最优配对如下：

// 字符	在 s 中的下标	在 t 中的下标	选择的配对	代价
// 'a'	0, 1	0, 2	(0, 0), (1, 2)	|0 - 0| + |1 - 2| = 1
// 'b'	2	1	(2, 1)	|2 - 1| = 1
// 最小排列差为 1 + 1 = 2。

// 示例 3：

// 输入： s = "abba", t = "baab"

// 输出： 4

// 解释：

// 两个字符都各出现两次，因此每个字符都有两种配对方式。最优配对如下：

// 字符	在 s 中的下标	在 t 中的下标	选择的配对	代价
// 'a'	0, 3	1, 2	(0, 1), (3, 2)	|0 - 1| + |3 - 2| = 2
// 'b'	1, 2	0, 3	(1, 0), (2, 3)	|1 - 0| + |2 - 3| = 2
// 最小排列差为 2 + 2 = 4。

 

// 提示：

// 1 <= s.length == t.length <= 5 * 105
// s 和 t 仅由小写英文字母组成。
// t 是 s 的字母异位词。


#include "lc_pub.h"

class Solution {
public:
    long long findPermutationDifference(string s, string t) {
        int n=s.size();
        unordered_map<char, vector<int>> p1, p2;
        for (int i=0;i<n;i++) {
            p1[s[i]].push_back(i);
            p2[t[i]].push_back(i);
        }
        long long ans=0;
        for (auto &[c,arr1]: p1) {
            for (int i=0;i<arr1.size();i++) {
                ans+=abs(arr1[i]-p2[c][i]);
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
    cout<<so.countSubarrays(nums)<<endl;

    return 0;
}
