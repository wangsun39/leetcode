// 给你一个大小为 n x 3 的二维整数数组 events，一个 3 x 3 的整数矩阵 transitionCost，以及一个长度为 3 的整数数组 decay。

// 一共有 n 个时间步骤，编号为 0 到 n - 1。在每一个步骤中，你 恰好处于 3 个状态中的一个，分别标记为 0、1 和 2。在步骤 i 处于状态 s 可以获得 events[i][s] 分。

// 步骤 0 的状态由你自由选择，且不需要支付任何代价。

// 对于从 1 到 n - 1 的每个步骤 i，设 prev 为步骤 i - 1 的状态，cur 为步骤 i 的状态。你必须在步骤 i 支付 恰好一种 惩罚：

// 如果 cur != prev，你需要支付 transitionCost[prev][cur]。
// 如果 cur == prev，你需要支付 decay[cur] * k，其中 k 是满足步骤 i - k 到步骤 i - 1 全部 处于状态 cur 的 最大 整数。
// 你的 得分 是获得的所有分数 减去 支付的所有 惩罚 的总和。

// 返回你能获得的 最大 得分。

// 请注意，transitionCost 不一定是 对称 的。

 

// 示例 1：

// 输入： events = [[9,2,1],[8,3,1],[2,7,1],[9,2,1]], transitionCost = [[0,1,6],[1,0,6],[6,6,0]], decay = [4,1,1]

// 输出： 27

// 解释：

// 选择状态 [0, 0, 1, 0]。

// 步骤	状态	得分	惩罚	累积得分
// 0	0	9	0 (免费)	9
// 1	0	8	4 (保持, k = 1)	13
// 2	1	7	1 (切换)	19
// 3	0	9	1 (切换)	27
// 因此，答案是 27。

// 示例 2：

// 输入： events = [[5,1,1],[1,8,1],[5,1,1]], transitionCost = [[0,2,9],[9,0,9],[9,9,0]], decay = [1,1,1]

// 输出： 11

// 解释：

// 选择状态 [0, 1, 1]。

// 步骤	状态	得分	惩罚	累积得分
// 0	0	5	0 (免费)	5
// 1	1	8	2 (切换)	11
// 2	1	1	1 (保持, k = 1)	11
// 因此，答案是 11。

// 示例 3：

// 输入： events = [[6,2,1],[6,2,1],[6,2,1]], transitionCost = [[0,9,9],[9,0,9],[9,9,0]], decay = [1,1,1]

// 输出： 15

// 解释：

// 选择状态 [0, 0, 0]。

// 步骤	状态	得分	惩罚	累积得分
// 0	0	6	0 (免费)	6
// 1	0	6	1 (保持, k = 1)	11
// 2	0	6	2 (保持, k = 2)	15
// 因此，答案是 15。

// 示例 4：

// 输入： events = [[-1,-4,-4],[-1,-4,-4]], transitionCost = [[0,5,5],[5,0,5],[5,5,0]], decay = [3,3,3]

// 输出： -5

// 解释：

// 选择状态 [0, 0]。

// 步骤	状态	得分	惩罚	累积得分
// 0	0	-1	0 (免费)	-1
// 1	0	-1	3 (保持, k = 1)	-5
// 因此，答案是 -5。

 

// 提示：

// 1 <= n == events.length <= 1000
// events[i].length == 3
// -105 <= events[i][j] <= 105
// transitionCost.length == transitionCost[u].length == 3
// 0 <= transitionCost[u][v] <= 109
// transitionCost[u][u] == 0
// decay.length == 3
// 0 <= decay[s] <= 105


#include "lc_pub.h"

class Solution {
    public:
        long long maxScore(vector<vector<int>>& events, vector<vector<int>>& transitionCost, vector<int>& decay) {
            int n = events.size();
            static long long dp[1005][1005][3];  // 静态区，避免栈溢出
    
            // 只初始化实际用到的 n*n*3 区域
            for (int i = 0; i < n; i++)
                for (int ii = 0; ii < n; ii++)
                    dp[i][ii][0] = dp[i][ii][1] = dp[i][ii][2] = INT64_MIN;
    
            dp[0][0][0] = events[0][0];
            dp[0][0][1] = events[0][1];
            dp[0][0][2] = events[0][2];
    
            for (int i = 1; i < n; i++) {
                for (int ii = 0; ii < i; ii++) {   // 连续相同状态个数
                    for (int j = 0; j < 3; j++) {
                        for (int k = 0; k < 3; k++) {
                            if (j != k)
                                dp[i][0][k] = max(dp[i][0][k], dp[i-1][ii][j] + events[i][k] - transitionCost[j][k]);
                            else
                                dp[i][ii+1][k] = max(dp[i][ii+1][k], dp[i-1][ii][j] + events[i][k] - decay[k] * (ii+1));
                        }
                    }
                }
            }
    
            long long ans = dp[n-1][0][0];
            for (int i = 0; i < n; i++)
                for (int j = 0; j < 3; j++)
                    ans = max(ans, dp[n-1][i][j]);
            return ans;
        }
    };

    
int main()
{
    cout<<"test let us start! %s" << __cplusplus <<std::endl;
    vector<vector<int>> events = {{9, 2, 1}, {8, 3, 1}, {2, 7, 1}, {9, 2, 1}};
    vector<vector<int>> transitionCost = {{0, 1, 6}, {1, 0, 6}, {6, 6, 0}};
    vector<int> decay = {4, 1, 1};
    auto items=parseGrid("[[2,4],[3,2],[4,1],[6,4],[12,4]]");
    Solution so;
    cout<<so.maxScore(events, transitionCost, decay)<<endl;

    return 0;
}
