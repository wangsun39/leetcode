# 给你一个由 互不相同 的整数组成的数组 nums。
#
# 对于一个 子数组，记：
#
# mx 为该子数组的 最大值。
# mn 为该子数组的 最小值。
# 子数组的 极值比 定义为 mx / mn，其中除法结果 向下取整。例如，4 / 3 = 1，13 / 5 = 2。
#
# 返回 nums 的所有子数组的 极值比 之和。
#
# 子数组 是数组中一段连续且非空的元素序列。
#
#
#
# 示例 1：
#
# 输入： nums = [2,5,3]
#
# 输出： 8
#
# 解释：
#
# 子数组	元素	最大值	最小值	极值比
# nums[0..0]	[2]	2	2	2 / 2 = 1
# nums[0..1]	[2, 5]	5	2	5 / 2 = 2
# nums[0..2]	[2, 5, 3]	5	2	5 / 2 = 2
# nums[1..1]	[5]	5	5	5 / 5 = 1
# nums[1..2]	[5, 3]	5	3	5 / 3 = 1
# nums[2..2]	[3]	3	3	3 / 3 = 1
# 这 6 个子数组的极值比之和为 1 + 2 + 2 + 1 + 1 + 1 = 8。
#
# 示例 2：
#
# 输入： nums = [2,10]
#
# 输出： 7
#
# 解释：
#
# 子数组	元素	最大值	最小值	极值比
# nums[0..0]	[2]	2	2	2 / 2 = 1
# nums[0..1]	[2, 10]	10	2	10 / 2 = 5
# nums[1..1]	[10]	10	10	10 / 10 = 1
# 这 3 个子数组的极值比之和为 1 + 5 + 1 = 7。
#
# 示例 3：
#
# 输入： nums = [1]
#
# 输出： 1
#
# 解释：
#
# 唯一的子数组是 [1]，其极值比为 1 / 1 = 1。因此，答案为 1。
#
#
#
# 提示：
#
# 1 <= nums.length <= 105
# 1 <= nums[i] <= 105
# nums 中的所有整数 互不相同。

from leetcode.allcode.competition.mypackage import *

MIN = lambda a, b: b if b < a else a
MAX = lambda a, b: b if b > a else a

class Solution:
    def extremumRatioSum(self, nums: list[int]) -> int:
        n = len(nums)
        left, right = [-1] * n, [n] * n  # 左右侧第一个比 nums[i] 小的位置
        st = []
        poped = []  # 记录右侧单调栈的pop过程，方便后续恢复现场
        pop_nums = [0] * n  # 恢复现场需要在位置i，需要使用poped中的元素个数
        st_l, st_r = [], []  # 左右两侧 的单调栈，记录第一个比 nums[i] 大的位置
        for i in range(n - 1, - 1, -1):
            while st and nums[st[-1]] > nums[i]:
                st.pop()
            if st:
                right[i] = st[-1]
            st.append(i)
            while st_r and nums[st_r[-1]] < nums[i]:
                poped.append(st_r.pop())
                pop_nums[i] += 1
            # if st_r:
            #     right[i] = st_r[-1]
            st_r.append(i)

        mx = max(nums)
        ans = (n + 1) * n // 2   # 枚举每个nums[i]时，都要从 1 * nums[i] 开始枚举，这种对于所有子数组都是可以满足的，在此提前计算，后续处理都从 2 * * nums[i] 开始
        st = []
        for i, x in enumerate(nums):
            while st and nums[st[-1]] > nums[i]:
                st.pop()
            if st:
                left[i] = st[-1]
            st.append(i)
            while st_l and nums[st_l[-1]] < nums[i]:
                st_l.pop()
            st_l.append(i)

            tot = (i - left[i]) * (right[i] - i)  # 以x为最小值的最有子数组个数
            # 在左右单调上进行二分查找
            for y in range(2 * x, mx + 1, x):  # 枚举 x 的倍数
                # 在左右单调栈上找出，不超过x的倍数y的边界，计算所有最大值不超过y的子数组个数
                p1 = bisect_right(st_l, -y, key=lambda j: -nums[j])  # st_l,st_r都是单调减的，需要特别处理一下
                p2 = bisect_right(st_r, -y, key=lambda j: -nums[j])
                # print(p1, p2)
                # 计算出子数组最大值<y的子数组个数，利用左右乘法原理
                if p1 > 0:
                    x1 = i - MAX(left[i], st_l[p1 - 1])
                else:
                    x1 = i - left[i]
                if p2 > 0:
                    x2 = MIN(right[i], st_r[p2 - 1]) - i
                else:
                    x2 = right[i] - i
                ans += tot - x1 * x2

            # 恢复右侧单调栈
            st_r.pop()
            for _ in range(pop_nums[i]):
                st_r.append(poped.pop())

        return ans



so = Solution()
print(so.extremumRatioSum([2,1,4]))  # 13
print(so.extremumRatioSum([1,2,4]))  # 11
print(so.extremumRatioSum([1,3,2,4])) # 19
print(so.extremumRatioSum([2,1]))
print(so.extremumRatioSum([2,5,3]))

