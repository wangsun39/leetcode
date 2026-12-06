// 给你两个整数 numAdults 和 numChildren。

// 一家糖果店有两个队列。成人队列里有 numAdults 个成人，而儿童队列里有 numChildren 个儿童，后面还跟着一个名叫 Bob 的孩子，总共有 numChildren + 1 个儿童。

// 每过 5 分钟（从时间 0 开始），糖果店会打开一袋装有 12 颗糖果的袋子，并立即将它们分发给队列最前面的人，每人分得一颗糖。每个人在收到糖果后会离开队列。

// 每袋糖果的分配规则如下：

// 8 颗糖果分给儿童队列，4 颗糖果分给成人队列。
// 如果任一队列的人数少于其分配的份额，多余的糖果将分配给另一个队列。
// 每个人在领到一颗糖果后离开队列。两条队列都为空后剩下的糖果则不再使用。

// 返回 Bob 收到糖果的时间（以分钟为单位）。

 

// 示例 1:

// 输入：numAdults = 9, numChildren = 15

// 输出：5

// 解释：

// 在 time = 0 时，第一袋糖果分发给了 4 个成人和 8 个儿童。
// 分发后，成人队列中还剩 5 个成人，儿童队列中在 Bob 之前还剩 7 个儿童，这使得他成为儿童队列中的第 8 个儿童。
// 在 time = 5 时，第二袋糖果被打开，Bob 收到了一颗糖果。因此，答案是 5。
// 示例 2:

// 输入：numAdults = 6, numChildren = 16

// 输出：5

// 解释：

// 在 time = 0 时，第一袋糖果分发给了 4 个成人和 8 个儿童。
// 分发后，成人队列中还剩 2 个成人，儿童队列中在 Bob 之前还剩 8 个儿童，这使得他成为儿童队列中的第 9 个儿童。
// 在 time = 5 时，第二袋糖果被打开。剩余的 2 个成人收到了糖果，留下 10 颗糖果分给儿童队列。因为 Bob 是队列中的第 9 个儿童，所以他收到了一颗糖果。因此，答案是 5。
// 示例 3：

// 输入：numAdults = 7, numChildren = 3

// 输出：0

// 解释：

// 在 time = 0 时，第一袋糖果被打开。共有 7 个成人和 4 个儿童（包括 Bob），总共 11 个人。
// 儿童队列用掉了8颗糖果中的4颗。剩余未使用的4颗糖果转给成人队列，使成人队列共有8颗糖果，足够分给全部7位成人。
// 每个人都领到了一颗糖果，包括Bob。因此，答案是0。
 

// 提示:

// 0 <= numAdults, numChildren <= 100


#include "lc_pub.h"

class Solution {
public:
    int candyDistribution(int numAdults, int numChildren) {
        int ans = 0;
        while (true) {
            int x1=8,x2=4;
            if (numChildren < x1) {
                return ans;
            }
            else {
                numChildren-=x1;
                x1=0;
            }
            if (numAdults<x2) {
                x2-=numAdults;
                numAdults=0;
            }
            else {
                numAdults-=x2;
                x2=0;
            }
            if (x2) {
                if (x2>numChildren) return ans;
                numChildren-=x2;
            }

            ans+=5;
        }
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
    cout<<so.candyDistribution(2, 18)<<endl;

    return 0;
}
