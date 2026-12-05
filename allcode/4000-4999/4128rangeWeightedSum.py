# 给你一个长度为 n 的整数数组 nums 和一个二维整数数组 queries。
#
# 按顺序处理这些查询：
#
# [1, idxi, vali]：将 nums[idxi] 设置为 vali。
# [2, li, ri]：计算从 li 到 ri（闭区间）的 子数组 的 加权和 ：
# nums[li] + 2 * nums[li + 1] + ... + (ri - li + 1) * nums[ri]。
# 返回一个整数数组，按顺序包含所有类型 2 查询的结果。
#
# 子数组 是数组中连续的 非空 元素序列。
#
#
#
# 示例 1:
#
# 输入: nums = [1,2,3,4,5], queries = [[2,0,2],[1,2,6],[2,1,3],[2,3,4]]
#
# 输出: [14,26,14]
#
# 解释:
#
# i	queries[i]	操作	nums	结果
# 0	[2, 0, 2]	1*1 + 2*2 + 3*3 = 14	[1, 2, 3, 4, 5]	14
# 1	[1, 2, 6]	更新 nums[2] = 6	[1, 2, 6, 4, 5]	-
# 2	[2, 1, 3]	1*2 + 2*6 + 3*4 = 26	[1, 2, 6, 4, 5]	26
# 3	[2, 3, 4]	1*4 + 2*5 = 14	[1, 2, 6, 4, 5]	14
# 因此，answer = [14, 26, 14]。
#
# 示例 2:
#
# 输入: nums = [10,20], queries = [[1,0,5],[1,1,15]]
#
# 输出: []
#
# 解释:
#
# i	queries[i]	操作	nums	结果
# 0	[1, 0, 5]	更新 nums[0] = 5	[5, 20]	-
# 1	[1, 1, 15]	更新 nums[1] = 15	[5, 15]	-
# 因此，answer = []。
#
# 示例 3:
#
# 输入: nums = [2,3,3,6], queries = [[2,0,3],[2,3,3],[1,3,4],[2,0,3],[2,1,3]]
#
# 输出: [41,6,33,21]
#
# 解释:
#
# i	queries[i]	操作	nums	结果
# 0	[2, 0, 3]	1*2 + 2*3 + 3*3 + 4*6 = 41	[2, 3, 3, 6]	41
# 1	[2, 3, 3]	1*6 = 6	[2, 3, 3, 6]	6
# 2	[1, 3, 4]	更新 nums[3] = 4	[2, 3, 3, 4]	-
# 3	[2, 0, 3]	1*2 + 2*3 + 3*3 + 4*4 = 33	[2, 3, 3, 4]	33
# 4	[2, 1, 3]	1*3 + 2*3 + 3*4 = 21	[2, 3, 3, 4]	21
# 因此，answer = [41, 6, 33, 21]。
#
#
#
# 提示:
#
# 1 <= n == nums.length <= 105
# 1 <= nums[i] <= 105
# 1 <= queries.length <= 105
# queries[i] = [1, idxi, vali] 或 queries[i] = [2, li, ri]
# 0 <= idxi <= n - 1
# 1 <= vali <= 105
# 0 <= li <= ri <= n - 1

from leetcode.allcode.competition.mypackage import *

class Fenwick:
    # 所有函数参数下标从1开始，可以传入使用者的数值x+1的值
    __slots__ = ['f', 'nums']

    def __init__(self, n: int):
        # n 是能调用下面函数的下标最大值
        self.f = [0] * (n + 1)  # 关键区间
        self.nums = [0] * (n + 1)

    def add(self, i: int, val: int) -> None:  # nums[i] += val
        self.nums[i] += val
        while i < len(self.f):
            self.f[i] += val
            i += i & -i

    def update(self, i: int, val: int) -> None:  # nums[i] = val
        delta = val - self.nums[i]
        self.add(i, delta)

    def pre(self, i: int) -> int:  # 下标<=i的和
        res = 0
        while i > 0:
            res += self.f[i]
            i &= i - 1
        return res

    def query_one(self, idx: int):
        return self.nums[idx]

    def query(self, l: int, r: int) -> int:  # [l, r]  区间求和
        if r < l:
            return 0
        return self.pre(r) - self.pre(l - 1)


class Solution:
    def rangeWeightedSum(self, nums: list[int], queries: list[list[int]]) -> list[int]:
        n = len(nums)
        nums2 = [x * (i + 1) for i, x in enumerate(nums)]

        fw1 = Fenwick(n)
        for i, x in enumerate(nums):
            fw1.update(i + 1, x)

        fw2 = Fenwick(n)
        for i, x in enumerate(nums2):
            fw2.update(i + 1, x)

        ans = []
        for i, a, b in queries:
            if i == 1:
                fw1.update(a + 1, b)
                fw2.update(a + 1, b * (a + 1))
            else:
                s1 = fw1.query(a + 1, b + 1)
                s2 = fw2.query(a + 1, b + 1)
                ans.append(s2 - a * s1)
        return ans




so = Solution()
print(so.rangeWeightedSum(nums = [1,2,3,4,5], queries = [[2,0,2],[1,2,6],[2,1,3],[2,3,4]]))  # [14,26,14]


