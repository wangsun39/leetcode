# 给你一个长度为 n 的整数数组 nums，其中 nums 是区间 [0, n - 1] 内所有整数的一个 排列。
#
# 另给你两个长度相同的整数数组 pre 和 cost。
#
# 每次操作，选择一个下标 i，反转 nums 的前 pre[i] 个元素，代价为 cost[i]。你可以执行任意次操作。
#
# 例如，反转 [3, 0, 2, 1] 的前 3 个元素，得到 [2, 0, 3, 1]。
#
# 返回将数组按 升序 排列所需的 最小总代价。如果 无法 对数组完成排序，则返回 -1。
#
# 数组的 前缀 由其前 x 个元素组成，其中 1 <= x <= n。
#
# 排列 是将一个数组的所有元素重新排列后得到的序列。
#
#
#
# 示例 1：
#
# 输入： nums = [3,2,0,1], pre = [2,3,4], cost = [2,3,7]
#
# 输出： 9
#
# 解释：
#
# 反转前 pre[2] = 4 个元素，代价为 cost[2] = 7，得到 nums = [1, 0, 2, 3]。
# 反转前 pre[0] = 2 个元素，代价为 cost[0] = 2，得到 nums = [0, 1, 2, 3]。
# 总代价为 7 + 2 = 9。
# 示例 2：
#
# 输入： nums = [2,1,0], pre = [2,1], cost = [5,8]
#
# 输出： -1
#
# 解释：
#
# 使用给定的前缀长度无法完成排序，因此答案为 -1。
#
# 示例 3：
#
# 输入： nums = [0,1,3,2], pre = [2,3,4], cost = [1,1,9]
#
# 输出： 12
#
# 解释：
#
# 反转前 pre[1] = 3 个元素，代价为 cost[1] = 1，得到 nums = [3, 1, 0, 2]。
# 反转前 pre[2] = 4 个元素，代价为 cost[2] = 9，得到 nums = [2, 0, 1, 3]。
# 反转前 pre[1] = 3 个元素，代价为 cost[1] = 1，得到 nums = [1, 0, 2, 3]。
# 反转前 pre[0] = 2 个元素，代价为 cost[0] = 1，得到 nums = [0, 1, 2, 3]。
# 总代价为 1 + 9 + 1 + 1 = 12。
#
#
# 提示：
#
# 1 <= n == nums.length <= 8
# 0 <= nums[i] <= n - 1
# 1 <= pre.length == cost.length <= n
# 1 <= pre[i] <= n
# 1 <= cost[i] <= 105
# nums 是从 0 到 n - 1 的所有整数的一个排列。
# pre 中的整数 互不相同。

from leetcode.allcode.competition.mypackage import *

al = '01234567'
perms = []
dics = []
for i in range(1, 9):
    perms.append(list(''.join(x) for x in permutations(al[:i])))
    dics.append({x: i for i, x in enumerate(perms[-1])})  # 将每种排列对应到一个id， id 为图中一个点

class Solution:
    def sortArray(self, nums: list[int], pre: list[int], cost: list[int]) -> int:
        n = len(nums)
        m = len(pre)

        dic = dics[n - 1]
        perm = perms[n - 1]

        def dijkstra(g: List[List[Tuple[int]]], start: int, n: int) -> List[int]:
            # dist = [inf] * len(g)   # 注意这个地方可能要替换成 n
            dist = [inf] * n
            dist[start] = 0
            h = [(0, start)]
            while h:
                d, x = heappop(h)
                if d > dist[x]:
                    continue
                for y, wt in g[x]:
                    new_d = d + wt
                    if new_d < dist[y]:
                        dist[y] = new_d
                        heappush(h, (new_d, y))
            return dist

        g = defaultdict(list)
        for per in perm:
            for i in range(m):
                p, c = pre[i], cost[i]
                per2 = per[:p][::-1] + per[p:]
                g[dic[per]].append([dic[per2], c])
                g[dic[per2]].append([dic[per], c])

        arr = ''.join([str(x) for x in nums])
        start = dic[arr]
        dest = dic[al[:n]]
        d = dijkstra(g, start, len(perm))
        if d[dest] < inf:
            return d[dest]
        return - 1



so = Solution()
print(so.sortArray(nums = [3,2,0,1], pre = [2,3,4], cost = [2,3,7]))


