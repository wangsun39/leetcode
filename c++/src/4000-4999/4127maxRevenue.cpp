// 给你一个 严格递增 的整数数组 positions，其中 positions[i] 是城市 i 在一条直线上的位置，以及一个整数数组 revenue，其中 revenue[i] 是在城市 i 建造普通广告牌所能获得的收益。

// 同时给你两个整数 gap 和 boost。

// 你可以在每个城市 最多 建造一个广告牌。任意两个广告牌之间的距离必须 至少 为 gap，其中城市 i 和城市 j 之间的距离为 abs(positions[i] - positions[j])。

// 你 最多 可以将其中一个建造的广告牌设为 数字广告牌 。在城市 i 的数字广告牌可以获得 boost * revenue[i] 的收益，而不是 revenue[i]，但它与任何其他广告牌之间的距离必须 至少 为 2 * gap。

// 返回所能获得的 最大 总收益。

// 如果一个数组的每个元素都 严格大于 它 前一个 元素（如果存在），则称该数组是 严格递增 的。

 

// 示例 1:

// 输入: positions = [1,5,9], revenue = [2,3,4], gap = 4, boost = 2

// 输出: 10

// 解释:

// 在 positions[2] = 9 建造一个数字广告牌，获得收益 boost * revenue[2] = 2 * 4 = 8。
// 其他所有广告牌必须距离它至少 2 * gap = 8：
// positions[2] - positions[1] = 9 - 5 = 4，小于 8，因此不在该城市建广告牌。
// positions[2] - positions[0] = 9 - 1 = 8，可以建造广告牌。
// 在 positions[0] = 1 建造一个普通广告牌，获得收益 revenue[0] = 2。
// 总收益为 8 + 2 = 10。
// 示例 2:

// 输入: positions = [1,3,5], revenue = [2,6,3], gap = 2, boost = 2

// 输出: 12

// 解释:

// 在 positions[1] = 3 建造一个数字广告牌，获得收益 boost * revenue[1] = 2 * 6 = 12。
// 其他所有广告牌必须距离它至少 2 * gap = 4：
// positions[1] - positions[0] = 3 - 1 = 2，小于 4，因此不在该城市建广告牌。
// positions[2] - positions[1] = 5 - 3 = 2，小于 4，因此不在该城市建广告牌。
// 总收益为 12，来自这单个广告牌。
// 示例 3:

// 输入: positions = [1,3,5], revenue = [2,3,2], gap = 2, boost = 2

// 输出: 7

// 解释:

// 在所有三个城市都建造普通广告牌，这是允许的，因为不需要数字广告牌：
// positions[1] - positions[0] = 3 - 1 = 2，至少为 gap = 2。
// positions[2] - positions[1] = 5 - 3 = 2，至少为 gap = 2。
// 总收益为 2 + 3 + 2 = 7。
 

// 提示:

// 1 <= positions.length == revenue.length <= 105
// 1 <= positions[i], revenue[i] <= 105
// 1 <= gap, boost <= 105
// positions 按严格递增顺序排序


#include "lc_pub.h"

class Solution {
public:
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) {
        int n=positions.size();
        vector<long long> dp1(n,0),dp2(n,0),dp3(n,0),dp4(n,0);  // 分别表示在boost前，boost，和boost后，boost后后的 4种状态下的最大收益
        dp1[0]=revenue[0];
        dp2[0]=(long long)revenue[0]*boost;
        int p1=-1,p2=-1,p3=-1;
        long long ans=max(dp1[0],dp2[0]);
        long long mx2=0;  // dp2 的前缀最大值
        for (int i=1;i<n;i++) {
            while (positions[i]-positions[p1+1]>=gap) p1++;
            while (positions[i]-positions[p2+1]>=gap*2) {p2++;mx2=max(mx2, dp2[p2]);}
            while (dp2[p3+1]>0&&positions[i]-positions[p3+1]>=gap*2) p3++;
            dp1[i]=max((long long)revenue[i],dp1[i-1]);
            if (p1>=0) dp1[i]=max(dp1[i],dp1[p1]+revenue[i]);
            dp2[i]=(long long)revenue[i]*boost;
            if (p2>=0) dp2[i]=max(dp2[i],dp1[p2]+(long long)revenue[i]*boost);
            ans=max(ans,dp2[i]);
            dp3[i]=dp3[i-1];
            if (p3>=0) dp3[i]=max(dp3[i],mx2+revenue[i]);
            dp4[i]=dp4[i-1];
            if (p1>=0&&dp3[p1]>0) dp4[i]=max(dp4[i],max(dp3[p1],dp4[p1])+revenue[i]);
        }
        return ranges::max({dp1[n-1],ans,dp3[n-1],dp4[n-1]});
    }
};

    
int main()
{
    cout<<"test let us start! %s" << __cplusplus <<std::endl;
    vector<int> positions = {55227,55228,55231,55234};
    vector<int> revenue = {10,2,8,1};
    int gap = 3;
    int boost = 2;
    auto items=parseGrid("[[2,4],[3,2],[4,1],[6,4],[12,4]]");
    Solution so;
    cout<<so.maxRevenue(positions, revenue,gap,boost)<<endl;

    return 0;
}
