# 给你一个长度为 n 且仅由小写英文字母组成的字符串 s，以及一个字符串数组 queries，其中 queries[j] = "cjdj" 是一个由两个字符组成的字符串，满足 cj <= dj。
#
# 对于一次查询 queries[j]，只统计落在区间 cj 到 dj 之内（包含边界）的字母。s 中的其他所有字母都将被 忽略 。
#
# 如果一个下标 i （0 <= i < n - 1）满足 s[0..i] 中 不同 字母的数量 等于 s[i + 1..n - 1] 中 不同 字母的数量， 那么称它为该查询的 平衡分割点 。
#
# 返回一个整数数组 ans，其中 ans[j] 是对应于 queries[j] 的 最小 平衡分割点下标，如果不存在，则为 -1。
#
# 子串 是字符串中连续且 非空 的字符序列。
#
#
#
# 示例 1：
#
# 输入： s = "abcba", queries = ["ac","aa","bb","yz"]
#
# 输出： [-1,0,1,0]
#
# 解释：
#
# 被忽略的字母用 _ 表示。
#
# 查询	下标 i	s[0..i]	左侧计数	s[i + 1..n - 1]	右侧计数	答案
# "ac"	0	"a"	1	"bcba"	3	-1
# 1	"ab"	2	"cba"	3
# 2	"abc"	3	"ba"	2
# 3	"abcb"	3	"a"	1
# "aa"	0	"a"	1	"___a"	1	0
# "bb"	1	"_b"	1	"_b_"	1	1
# "yz"	0	"_"	0	"____"	0	0
# 因此，ans = [-1, 0, 1, 0]。
#
# 示例 2：
#
# 输入： s = "aabbc", queries = ["ac","ab","cc","dz"]
#
# 输出： [2,1,-1,0]
#
# 解释：
#
# 查询	下标 i	s[0..i]	左侧计数	s[i + 1..n - 1]	右侧计数	答案
# "ac"	2	"aab"	2	"bc"	2	2
# "ab"	1	"aa"	1	"bb_"	1	1
# "cc"	0	"_"	0	"___c"	1	-1
# 1	"__"	0	"__c"	1
# 2	"___"	0	"_c"	1
# 3	"____"	0	"c"	1
# "dz"	0	"_"	0	"____"	0	0
# 因此，ans = [2, 1, -1, 0]。
#
# 示例 3：
#
# 输入： s = "ab", queries = ["ab","aa","yz"]
#
# 输出： [0,-1,0]
#
# 解释：
#
# 查询	下标 i	s[0..i]	左侧计数	s[i + 1..n - 1]	右侧计数	答案
# "ab"	0	"a"	1	"b"	1	0
# "aa"	0	"a"	1	"_"	0	-1
# "yz"	0	"_"	0	"_"	0	0
# 因此，ans = [0, -1, 0]。
#
#
#
# 提示：
#
# 2 <= n == s.length <= 105
# s 仅由小写英文字母组成。
# 1 <= queries.length <= 105
# queries[j].length == 2
# queries[j] 仅包含小写英文字母。
# queries[j][0] <= queries[j][1]

from leetcode.allcode.competition.mypackage import *

class Solution:
    def balancedSplits(self, s: str, queries: list[str]) -> list[int]:
        c2i = {c: i for i, c in enumerate(ascii_lowercase)}
        s = [c2i[x] for x in s]
        pos = defaultdict(list)
        for i, x in enumerate(s):
            pos[x].append(i)
        m = len(queries)
        ans = [-1] * m
        group = defaultdict(list)
        for i, q in enumerate(queries):
            group[c2i[q[0]]].append([c2i[q[1]], i])

        for k, arr in group.items():
            arr.sort()

        for left, arr in group.items():
            right = left
            pre, suf = SortedList(), SortedList()

            def check(val):
                p1 = pre.bisect_right(val)
                p2 = suf.bisect_left(val + 1)
                l = p1  # [0, val] 中不同元素个数
                r = len(suf) - p2   # (val, n) 中不同元素个数
                return l - r  # >= 0 说明答案在左侧， < 0 说明答案在右侧

            for r, idx in arr:
                while right <= r:
                    if len(pos[right]):
                        pre.add(pos[right][0])
                        suf.add(pos[right][-1])
                    right += 1
                n = len(pre)
                if n == 0:
                    ans[idx] = 0
                    continue

                lo, hi = -1, len(s) - 1  # 二分所有下标
                while lo + 1 < hi:
                    mid = (lo + hi) // 2
                    if check(mid) >= 0:
                        hi = mid
                    else:
                        lo = mid
                if check(hi) == 0:
                    ans[idx] = hi
        return ans


so = Solution()
print(so.balancedSplits(s = "abcba", queries = ["ac","aa","bb","yz"]))


