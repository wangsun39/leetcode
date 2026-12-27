// 给你两个字符串 word 和 chars，以及一个与 chars 长度相同的整数数组 limits。

// 对于每个下标 i，chars[i] 在 word 中的前 limits[i] 次 出现 各得 1 分。

// 此后，chars[i] 每次出现得 0 分。word 中未出现在 chars 中的字符也各得 0 分。

// 返回 word 的 总分，即其中所有字符的得分之和。

 

// 示例 1：

// 输入： word = "aabbc", chars = "abc", limits = [2,1,3]

// 输出： 4

// 解释：

// 'a' 出现了两次，每次得 1 分。
// 'b' 第一次出现得 1 分，第二次出现得 0 分。
// 'c' 只出现了一次，得 1 分。
// 因此，总分为 2 + 1 + 1 = 4。

// 示例 2：

// 输入： word = "aba", chars = "abc", limits = [1,2,5]

// 输出： 2

// 解释：

// 'a' 第一次出现得 1 分，第二次出现得 0 分。
// 'b' 只出现了一次，得 1 分。
// 'c' 未在 word 中出现，因此得 0 分。
// 因此，总分为 1 + 1 + 0 = 2。

// 示例 3：

// 输入： word = "leetcode", chars = "etc", limits = [2,1,2]

// 输出： 4

// 解释：

// 'e' 前两次出现各得 1 分，第三次出现得 0 分。
// 't' 只出现了一次，得 1 分。
// 'c' 只出现了一次，得 1 分。
// 其余字符（'l'、'o'、'd'）均未出现在 chars 中，因此各得 0 分。
// 因此，总分为 2 + 1 + 1 = 4。

 

// 提示：

// 1 <= word.length <= 100
// 1 <= chars.length == limits.length <= 26
// 1 <= limits[i] <= 100
// word 和 chars 仅由小写英文字母组成。
// chars 中的所有字符互不相同。


#include "lc_pub.h"

class Solution {
public:
    int calculateScore(string word, string chars, vector<int>& limits) {
        unordered_map<char,int>c1,c2;
        for (int i=0;i<chars.size();i++) {
            c2[chars[i]]=limits[i];
        }
        int ans=0;
        for (char c: word) {
            c1[c]++;
            if (c1[c]<=c2[c]) ans++;
        }
        return ans;
    }
};

    
int main()
{
    cout<<"test let us start! %s" << __cplusplus <<std::endl;
    auto items=parseGrid("[[2,4],[3,2],[4,1],[6,4],[12,4]]");
    Solution so;

    return 0;
}
