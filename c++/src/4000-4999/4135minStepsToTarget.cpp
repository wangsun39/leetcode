// 给你一个大小为 m × n 的二维整数数组 grid 和一个长度为 2 的整数数组 target，其中 target = [tr, tc] 表示目标单元格。

// 每个单元格 (r, c) 都有四个方向：上、下、左和右。开放方向表示可以穿过单元格在该方向上的边，封闭方向则无法通行。这些方向由一个 4 位整数掩码 grid[r][c] 定义，其中置位表示对应方向开放：

// 位下标	值	方向
// 0	1	上
// 1	2	右
// 2	4	下
// 3	8	左
// 你可以沿开放方向从一个单元格移动到相邻单元格。对于任意两个相邻单元格，它们的公共边在两个单元格中要么都开放，要么都封闭。

// 你只能从具有朝向网格外部的开放方向的边界单元格进入网格。进入网格或在相邻单元格之间移动一次，均计为 1 步。

// 返回到达单元格 target 所需的 最少 步数。如果无法到达，则返回 -1。

 

// 示例 1：

// ​​​​​​​

// 输入： grid = [[3,12,0],[0,3,8]], target = [1,2]

// 输出： 4

// 解释：

// 路径上相关单元格的开放方向如下：

// grid[0][0] = 3 (0011) → 上、右。由于第 0 行位于网格的上边界，向上的开放方向朝向网格外部，因此可以从这里进入。
// grid[0][1] = 12 (1100) → 下、左。
// grid[1][1] = 3 (0011) → 上、右。
// grid[1][2] = 8 (1000) → 左。
// 到达 target = [1, 2] 的最优路径如下：

// 从网格外部穿过单元格 (0, 0) 开放的上边进入该单元格（1 步）。
// 向右移动到单元格 (0, 1)（1 步）。
// 向下移动到单元格 (1, 1)（1 步）。
// 向右移动到单元格 (1, 2)（1 步）。
// 因此，答案为 4。

// 示例 2：

// ​​​​​​​

// 输入： grid = [[6,12],[3,9]], target = [1,1]

// 输出： -1

// 解释：

// 各单元格的开放方向如下：

// grid[0][0] = 6 (0110) → 右、下。
// grid[0][1] = 12 (1100) → 下、左。
// grid[1][0] = 3 (0011) → 上、右。
// grid[1][1] = 9 (1001) → 上、左。
// 所有开放方向都通向相邻单元格，没有任何开放方向朝向网格外部。由于没有合法的入口，无法到达目标单元格。

// 示例 3：

// 输入： grid = [[1]], target = [0,0]

// 输出： 1

// 解释：

// 单元格 (0, 0) 的值为 1（向上开放）。由于第 0 行位于网格的上边界，这个方向朝向网格外部。直接进入该单元格，只需 1 步即可到达目标。

 

// 提示：

// 1 <= m == grid.length, n == grid[i].length <= 1000
// 1 <= m * n <= 105
// 0 <= grid[r][c] <= 15
// target = [tr, tc]
// 0 <= tr < m
// 0 <= tc < n
// 对于任意两个相邻单元格，它们的公共边在两个单元格中要么都开放，要么都封闭。


#include "lc_pub.h"

static constexpr int DIRS[4][3] = {{0, 1, 2}, {0, -1, 8}, {1, 0, 4}, {-1, 0, 1}};

class Solution {
public:
    int minStepsToTarget(vector<vector<int>>& grid, vector<int>& target) {
        int r=grid.size(),c=grid[0].size();
        vector<vector<int>> dis(r, vector<int>(c,0));
        deque<vector<int>> dq1,dq2;
        for (int i=0;i<c;i++) {
            if (grid[0][i]&1) {
                dis[0][i]=1;
                dq1.push_back({0,i});
            }
            if (dis[r-1][i]==0)
                if (grid[r-1][i]&(1<<2)) {
                    dis[r-1][i]=1;
                    dq1.push_back({r-1,i});
                }
        }
        for (int i=0;i<r;i++) {
            if (grid[i][0]&(1<<3) && dis[i][0]==0) {
                dis[i][0]=1;
                dq1.push_back({i,0});
            }
            if (dis[i][c-1]==0)
                if (grid[i][c-1]&(1<<1)) {
                    dis[i][c-1]=1;
                    dq1.push_back({i,c-1});
                }
        }
        int d=2;
        while (dq1.size()) {
            while (dq1.size()) {
                auto xy = dq1.front();
                if (xy[0]==target[0]&&xy[1]==target[1]) return d-1;
                dq1.pop_front();
                for (int i=0;i<4;i++) {
                    int x=xy[0]+DIRS[i][0],y=xy[1]+DIRS[i][1];
                    if (0<=x&&x<r&&0<=y&&y<c&&dis[x][y]==0&&grid[xy[0]][xy[1]]&DIRS[i][2]) {
                        dis[x][y]=d;
                        dq2.push_back({x,y});
                    }
                }
            }
            swap(dq1, dq2);
            dq2.clear();
            d++;
        }
        return -1;
    }
};

    
int main()
{
    cout<<"test let us start! %s" << __cplusplus <<std::endl;
    vector<vector<int>> grid = {{2}};
    vector<int> target = {0, 0};
    auto items=parseGrid("[[2,4],[3,2],[4,1],[6,4],[12,4]]");
    Solution so;
    cout<<so.minStepsToTarget(grid, target)<<endl;

    return 0;
}
