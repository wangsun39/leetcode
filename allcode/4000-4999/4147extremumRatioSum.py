# 给你一个整数数组 nums。
#
# 对于一个 子数组，设：
#
# mx 为子数组的 最大值。
# mn 为子数组的 最小值。
# 子数组的 极值比 定义为 mx / mn，其中除法是 精确 执行的，不进行四舍五入。例如，3 / 2 = 1.5 且 7 / 4 = 1.75。
#
# 返回 nums 所有子数组的 极值比 之和。
#
# 与真实答案误差在 10-5 以内的答案将被接受。标准的 64 位浮点数类型（如 C++ 和 Java 中的 double，JavaScript 中的 Number，以及 Python 中的 float）具有足够的精度来满足此误差范围。
#
# 子数组 是数组中连续且非空的元素序列。
#
#
#
# 示例 1：
#
# 输入： nums = [1,3,2]
#
# 输出： 10.50000
#
# 解释：
#
# 子数组	元素	最大值	最小值	极值比
# nums[0..0]	[1]	1	1	1 / 1 = 1
# nums[0..1]	[1, 3]	3	1	3 / 1 = 3
# nums[0..2]	[1, 3, 2]	3	1	3 / 1 = 3
# nums[1..1]	[3]	3	3	3 / 3 = 1
# nums[1..2]	[3, 2]	3	2	3 / 2 = 1.5
# nums[2..2]	[2]	2	2	2 / 2 = 1
# 所有 6 个子数组的极值比之和为 1 + 3 + 3 + 1 + 1.5 + 1 = 10.5。
#
# 示例 2：
#
# 输入： nums = [3,7]
#
# 输出： 4.33333
#
# 解释：
#
# 子数组	元素	最大值	最小值	极值比
# nums[0..0]	[3]	3	3	3 / 3 = 1
# nums[0..1]	[3, 7]	7	3	7 / 3 ≈ 2.33333
# nums[1..1]	[7]	7	7	7 / 7 = 1
# 所有 3 个子数组的极值比之和为 1 + 7 / 3 + 1 ≈ 4.33333。
#
# 示例 3：
#
# 输入： nums = [6,6,6,6,6]
#
# 输出： 15.00000
#
# 解释：
#
# 所有 15 个子数组的最大值均为 6，最小值也均为 6。因此，每个子数组的极值比为 6 / 6 = 1。
#
# 因此，所有子数组的极值比之和为 15。
#
#
#
# 提示：
#
# 1 <= nums.length <= 5 * 104
# 1 <= nums[i] <= 5 * 104

from leetcode.allcode.competition.mypackage import *

MIN = lambda a, b: b if b < a else a
MAX = lambda a, b: b if b > a else a

class Solution:
    def extremumRatioSum(self, nums: list[int]) -> float:
        n = len(nums)

        def solve(l, r):
            if l == r: return 1
            mid = (l + r) // 2
            ans = solve(l, mid) + solve(mid + 1, r)  # 分治两个子数组

            # 下面处理左右端点分别在左右的子数组
            # 预处理右侧前缀最小值和最大值
            rmin = [nums[mid + 1]] * (r - mid + 1)
            rmax = [nums[mid + 1]] * (r - mid + 1)
            r_sum_min = [0] * (r - mid + 1)  # 前缀最小值倒数和
            r_sum_max = [0] * (r - mid + 1)  # 前缀最大值和
            r_sum_div = [0] * (r - mid + 1)  # 前缀最大值和
            for i in range(1, r - mid + 1):
                x = nums[mid + i]
                rmin[i] = MIN(rmin[i - 1], x)
                rmax[i] = MAX(rmax[i - 1], x)
                r_sum_max[i] = r_sum_max[i - 1] + rmax[i]
                r_sum_min[i] = r_sum_min[i - 1] + 1/rmin[i]
                r_sum_div[i] = r_sum_div[i - 1] + rmax[i]/rmin[i]

            lmin = lmax = nums[mid]
            p = q = mid + 1
            for i in range(mid, l - 1, -1):
                lmin = MIN(lmin, nums[i])
                lmax = MAX(lmax, nums[i])
                while p < r + 1 and nums[p] >= lmin:  # 右侧第一个小于lmin的位置
                    p += 1
                while q < r + 1 and nums[q] <= lmax:  # 右侧第一个大于lmax的位置
                    q += 1

                # 右侧分为三段
                # [mid + 1, MIN(p,q)), [MIN(p,q), MAX(p,q)), [MAX(p,q), r + 1)
                if p < q:
                    ans += lmax / lmin * (p - mid - 1)
                    ans += lmax * (r_sum_min[q - mid - 1] - r_sum_min[p - mid - 1])
                    ans += r_sum_div[r + 1 - mid - 1] - r_sum_div[q - mid - 1]
                else:
                    ans += lmax / lmin * (q - mid - 1)
                    ans += (r_sum_max[p - mid - 1] - r_sum_max[q - mid - 1]) / lmin
                    ans += r_sum_div[r + 1 - mid - 1] - r_sum_div[p - mid - 1]

            # print(l, r, ans)
            return ans

        return solve(0, n - 1)


so = Solution()
print(so.extremumRatioSum([2,4,5,4]))
print(so.extremumRatioSum([6,6,6,6]))
print(so.extremumRatioSum([3,7]))
print(so.extremumRatioSum([1,3,2]))

