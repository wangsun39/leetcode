// 给你四个整数 x、fastRate、slowRate 和 t，其中 x 是当前等级，t 是可用总时间（分钟）。

// 从任意等级 p 升到等级 p + 1 遵循以下规则：

// 如果 p < 70，需要 fastRate 分钟。
// 如果 p >= 70，需要 slowRate 分钟。
// 只有经过 完整的所需时间 后，等级才会提升。
// 等级不能超过 100。
// 返回 t 分钟内能达到的 最大 等级。

 

// 示例 1：

// 输入： x = 68, fastRate = 2, slowRate = 5, t = 9

// 输出： 71

// 解释：

// 从等级 68 升到等级 70 需要 2 + 2 = 4 分钟。
// 从等级 70 升到等级 71 又需要 5 分钟，总计 4 + 5 = 9 分钟。
// 9 分钟已全部用完，因此无法再提升等级。
// 所以，最大可达等级是 71。
// 示例 2：

// 输入： x = 70, fastRate = 2, slowRate = 5, t = 12

// 输出： 72

// 解释：

// 从等级 70 升到等级 71 需要 5 分钟。
// 从等级 71 升到等级 72 又需要 5 分钟，总计 5 + 5 = 10 分钟。
// 剩余 2 分钟不足以达到等级 73。
// 所以，最大可达等级是 72。
 

// 提示：

// 1 <= x <= 100
// 1 <= fastRate <= slowRate <= 100
// 1 <= t <= 1000


#include "lc_pub.h"

class Solution {
public:
    int maxLevel(int x, int fastRate, int slowRate, int t) {
        if (x<70) {
            if ((70-x)*fastRate>=t) {
                return x+t/fastRate;
            }
            t-=(70-x)*fastRate;
            x=70;
        }

        if ((100-x)*slowRate<=t) return 100;
        return x+t/slowRate; 
    }
};

    
int main()
{
    cout<<"test let us start! %s" << __cplusplus <<std::endl;
    vector<int> nums = {2,100,2};
    auto items=parseGrid("[[2,4],[3,2],[4,1],[6,4],[12,4]]");
    Solution so;
    cout<<so.maxLevel(61,61,65,599)<<endl;

    return 0;
}
