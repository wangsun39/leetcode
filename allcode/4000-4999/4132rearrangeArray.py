# 给你一个整数数组 nums 和一个整数 k。
#
# 如果 nums 的某个 重新排列 中，没有任何一个 前缀 和 等于 k，则称该重新排列是 有效 的。
#
# 返回 nums 的 任意 一个有效重新排列。如果不存在有效的重新排列，则返回一个 空 数组。
#
# 数组的 前缀 是指从数组开头开始并延伸到数组中任意位置的子数组。
#
# 子数组 是数组中连续的 非空 元素序列。
#
#
#
# 示例 1:
#
# 输入: nums = [3,1,4,2], k = 5
#
# 输出: [1,2,3,4]
#
# 解释:
#
# nums 的有效重新排列之一是 [1, 2, 3, 4]。
# 该排列的前缀和分别为 1、3、6 和 10，其中没有一个等于 k = 5。
# 示例 2:
#
# 输入: nums = [1,2,3], k = 6
#
# 输出: []
#
# 解释:
#
# nums 的所有元素之和为 6，因此无论如何重新排列，整个数组的前缀和始终为 6。
# 因此，不存在有效的重新排列，答案为空数组。
#
#
# 提示:
#
# 1 <= nums.length <= 105
# 1 <= nums[i] <= 109
# 1 <= k <= 1014

from leetcode.allcode.competition.mypackage import *

class Solution:
    def rearrangeArray(self, nums: list[int], k: int) -> list[int]:
        n = len(nums)
        s = sum(nums)
        if s == k: return []
        if s < k: return nums
        if all(x == nums[0] for x in nums) and k % nums[0] == 0:
            return []
        ans = sorted(nums)

        if ans[-1] > k:
            return [ans[-1]] + ans[: -1]
        pre = 0
        for i, x in enumerate(ans):
            pre += x
            if pre == k:
                if ans[-1] > x:
                    ans[i], ans[n - 1] = ans[n - 1], ans[i]
                    return ans
                else:
                    for j in range(i - 1, -1, -1):
                        if ans[j] != x:
                            ans[j], ans[i + 1] = ans[i + 1], ans[j]  # 这步是关键，用i的后一项（实际值和ans[i]相同），与ans[j]交换
                            return ans
            elif pre > k:
                return ans




so = Solution()
print(so.rearrangeArray(nums = [3,1,4,2], k = 5))


