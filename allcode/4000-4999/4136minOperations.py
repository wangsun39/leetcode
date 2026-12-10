# 给你一个整数数组 nums。
#
# 你可以执行下述操作 任意 次（包括零次）：
#
# 选择两个整数 x 和 y，将 nums 中所有值为 x 的元素替换为 y。
# 返回将 nums 变成 回文数组 所需的 最少操作次数。
#
# 如果一个数组从左到右和从右到左读取的结果相同，则称它为 回文数组。
#
#
#
# 示例 1：
#
# 输入： nums = [1,2,3,3,1,4]
#
# 输出： 2
#
# 解释：
#
# 以下是一种将 nums 变成回文数组的操作序列：
#
# 选择 x = 1 和 y = 4，将 nums 变为 [4, 2, 3, 3, 4, 4]。
# 选择 x = 2 和 y = 4，将 nums 变为 [4, 4, 3, 3, 4, 4]，这是一个回文数组。
# 示例 2：
#
# 输入： nums = [1,2,3,4,5]
#
# 输出： 2
#
# 解释：
#
# 以下是一种将 nums 变成回文数组的操作序列：
#
# 选择 x = 1 和 y = 5，将 nums 变为 [5, 2, 3, 4, 5]。
# 选择 x = 4 和 y = 2，将 nums 变为 [5, 2, 3, 2, 5]，这是一个回文数组。
# 示例 3：
#
# 输入： nums = [3,4,3]
#
# 输出： 0
#
# 解释：
#
# nums 已经是一个回文数组。
#
#
#
# 提示：
#
# 1 <= nums.length <= 105
# 1 <= nums[i] <= 109

from leetcode.allcode.competition.mypackage import *

class Solution:
    def minOperations(self, nums: list[int]) -> int:
        n = len(nums)

        fa = {x: x for x in nums}  # 另一种写法，x不连续
        def find(x):
            if x != fa[x]:
                fa[x] = find(fa[x])
            return fa[x]

        def union(x, y):  # x 是代表元
            fa[find(y)] = find(x)

        for i in range(n // 2):
            union(nums[i], nums[n - 1 - i])

        for x in fa:
            find(x)

        subs = defaultdict(int)
        for k, v in fa.items():
            subs[v] += 1

        ans = 0
        for arr in subs.values():
            ans += arr - 1

        return ans



so = Solution()
print(so.minOperations([5,38,26,6,26,6,41,40]))
print(so.minOperations([1,2,3,3,1,4]))


