// 给你一个字符串 s，表示一条由一个或多个标记（token）组成的加密消息。

// 每个标记均由小写英文字母组成，后面紧跟一个 '#' 和一个表示其加密密钥的整数。标记之间用单个空格分隔。

// 要 解密 一个标记，将每个字母向 前 移动其密钥所指定的位数。字母表是循环的，因此将 'a' 向前移动一位会得到 'z'。

// 返回 解密后的消息 ，其中密钥已被移除，解密后的单词保持原有顺序，并用单个空格分隔。

 

// 示例 1:

// 输入: s = "abc#1"

// 输出: "zab"

// 解释:

// 标记 "abc#1" 的密钥为 1，因此每个字母都向前移动一位。
// 字母 'a' 循环到 'z'，而 'b' 和 'c' 分别变成 'a' 和 'b'。
// 因此，解密后的消息是 "zab"。
// 示例 2:

// 输入: s = "az#2 bcd#27"

// 输出: "yx abc"

// 解释:

// 标记 "az#2" 的密钥为 2，因此其字母向前移动两位，变成 "yx"。
// 标记 "bcd#27" 的密钥为 27，这等同于向前移动一位。其字母变成 "abc"。
// 因此，解密后的消息是 "yx abc"。
 

// 提示:

// 1 <= s.length <= 105
// s 由小写英文字母、'#'、数字和空格组成。
// 标记之间恰好由一个空格分隔，且不含前导或尾随空格。
// 每个标记包含一个或多个小写英文字母，后面紧跟 '#' 以及一个在 [1, 109] 范围内的整数（不含前导零）。


#include "lc_pub.h"

class Solution {
public:
    string decryptMessage(string s) {
        string ans;
        s += " ";
        int n=s.size();
        int start=0, p=0;
        while (p<n) {
            while (s[p] != '#') {
                p++;
            }
            int end=p;
            int v=0;
            p++;
            while (s[p] != ' ') {
                v=v*10+(s[p]-'0');
                p++;
            }
            v%=26;
            v=26-v;
            for (int i=start;i<end;i++) {
                ans+=('a'+(s[i]-'a'+v)%26);
            }
            p++;
            start=p;
            if (p<n)
                ans += ' ';
        }
        return ans;
    }
};

    
int main()
{
    cout<<"test let us start! %s" << __cplusplus <<std::endl;
    auto items=parseGrid("[[2,4],[3,2],[4,1],[6,4],[12,4]]");
    Solution so;
    cout<<so.decryptMessage("abc#1")<<endl;

    return 0;
}
