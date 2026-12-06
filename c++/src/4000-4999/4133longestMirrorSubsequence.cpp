// 给你一个整数数组 nums。

// 如果一个 非空子序列 的 前半部分 之和等于其 后半部分 之和，则称其为 镜像子序列 。

// 对于长度为 奇数 的子序列，在比较两部分之和时忽略 正中间 的元素。特别地，长度为 1 的子序列始终是镜像子序列。

// 返回一个整数，表示 nums 中 最长镜像子序列 的长度。

// 子序列 是指从另一个数组中删除一些或不删除元素，且不改变剩余元素顺序所得到的新数组。

 

// 示例 1:

// 输入: nums = [4,-5,9,2,3,-4]

// 输出: 5

// 解释:

// 其中一个最长镜像子序列是 [4, -5, 9, 3, -4]。
// 它的前半部分是 [4, -5]，和为 4 + (-5) = -1。
// 中间元素 9 被忽略。
// 它的后半部分是 [3, -4]，和为 3 + (-4) = -1。
// 因此，该子序列是一个长度为 5 的镜像子序列。
// 示例 2:

// 输入: nums = [1,2,1,2]

// 输出: 4

// 解释:

// 整个数组就是一个镜像子序列。
// 它的前半部分是 [1, 2]，和为 1 + 2 = 3。
// 它的后半部分是 [1, 2]，和为 1 + 2 = 3。
// 由于两部分之和相等，所以答案是 4。
// 示例 3:

// 输入: nums = [1,2,3]

// 输出: 1

// 解释:

// 不存在长度为 2 或 3 的镜像子序列，因此答案是 1。

 

// 提示:

// 1 <= nums.length <= 50
// -20 <= nums[i] <= 20


#include "lc_pub.h"

class Solution {
public:
    int longestMirrorSubsequence(vector<int>& nums) {
        int mn=ranges::min(nums),mx=ranges::max(nums);
        int n=nums.size(),m=max(abs(mn),abs(mx));
        if (n<2) return 1;
        int n2=2*m*n+1,h=m*n;
        vector<vector<vector<int>>> dp(n, vector<vector<int>>(n+1, vector<int>(n2, 0)));  // i开始的后缀，子序列个数为j，和为k的子序列是否存在  dp[i][j][k]
        dp[n-1][1][nums[n-1]+h]=1;
        dp[n-1][0][0]=1;
        for (int i=n-2;i>=0;i--) {
            dp[i][1][nums[i]+h]=1;
            int ii=n-i;
            for (int j=1;j<=n/2;j++) {
                for (int k1=-m*ii;k1<=m*ii;k1++) {
                    int k=k1+h;  // 转成数组下标
                    if (k<0||k>=n2) cout<<'a'<<k<<' '<<i<<' '<<j<<' '<<k1<<endl;
                    if (dp[i+1][j][k])dp[i][j][k]=1;
                    if (dp[i][j][k]) continue;
                    if (k-nums[i]>=0&&k-nums[i]<n2&&dp[i+1][j-1][k-nums[i]])dp[i][j][k]=1;
                }
            }
        }

        int ans=1;
        vector<vector<vector<int>>> pre(n, vector<vector<int>>(n+1, vector<int>(n2, 0)));  // 前缀中，子序列长度为i，和为j的子序列是否存在
        pre[0][1][nums[0]+h]=1;
        if (dp[1][1][nums[0]+h]) ans=2;
        if (n>=3&&dp[2][1][nums[0]+h]) ans=3;
        pre[0][0][0]=1;
        for (int i=1;i<n;i++) {
            pre[i][1][nums[i]+h]=1;
            for (int j=1;j<=min(n/2,i+1);j++) {
                for (int k1=-m*(i+1);k1<=m*(i+1);k1++) {
                    int k=k1+h;  // 转成数组下标
                    if (k<0||k>=n2) cout<<'b'<<k<<' '<<i<<' '<<j<<' '<<k1<<endl;
                    if (pre[i-1][j][k]) pre[i][j][k]=1;
                    if (k-nums[i]>=0&&k-nums[i]<n2&&pre[i-1][j-1][k-nums[i]])
                        pre[i][j][k]=1;
                    if (pre[i][j][k]) {
                        if (i+1<n&&dp[i+1][j][k]) ans=max(ans, j*2);
                        if (i+2<n&&dp[i+2][j][k]) ans=max(ans, j*2+1);
                    }
                }
            }
        }
        return ans;
    }
};

    
int main()
{
    cout<<"test let us start! %s" << __cplusplus <<std::endl;
    vector<int> nums = {1,1};
    int gap = 3;
    int boost = 2;
    auto items=parseGrid("[[2,4],[3,2],[4,1],[6,4],[12,4]]");
    Solution so;
    cout<<so.longestMirrorSubsequence(nums)<<endl;

    return 0;
}
