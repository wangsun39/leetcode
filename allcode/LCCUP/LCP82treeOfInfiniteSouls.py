# 探险家小扣终于来到了万灵之树前，挑战最后的谜题。 已知小扣拥有足够数量的链接节点和 n 颗幻境宝石，gem[i] 表示第 i 颗宝石的数值。现在小扣需要使用这些链接节点和宝石组合成一颗二叉树，其组装规则为：
#
# 链接节点将作为二叉树中的非叶子节点，且每个链接节点必须拥有 2 个子节点；
# 幻境宝石将作为二叉树中的叶子节点，所有的幻境宝石都必须被使用。
# 能量首先进入根节点，而后将按如下规则进行移动和记录：
#
# 若能量首次到达该节点时：
# 记录数字 1；
# 若该节点为叶节点，将额外记录该叶节点的数值；
# 若存在未到达的子节点，则选取未到达的一个子节点（优先选取左子节点）进入；
# 若无子节点或所有子节点均到达过，此时记录 9，并回到当前节点的父节点（若存在）。
# 如果最终记下的数依序连接成一个整数 num，满足 nummod p=target，则视为解开谜题。 请问有多少种二叉树的组装方案，可以使得最终记录下的数字可以解开谜题
#
# 注意：
#
# 两棵结构不同的二叉树，作为不同的组装方案
# 两棵结构相同的二叉树且存在某个相同位置处的宝石编号不同，也作为不同的组装方案
# 可能存在数值相同的两颗宝石
# 示例 1：
#
# 输入：gem = [2,3] p = 100000007 target = 11391299
#
# 输出：1
#
# 解释： 包含 2 个叶节点的结构只有一种。 假设 B、C 节点的值分别为 3、2，对应 target 为 11391299，如下图所示。 11391299 % 100000007 = 11391299，满足条件; 假设 B、C 节点的值分别为 2、3，对应 target 为 11291399; 11291399 % 100000007 = 11291399，不满足条件； 因此只存在 1 种方案，返回 1万灵 (1).gif
#
# 示例 2：
#
# 输入：gem = [3,21,3] p = 7 target = 5
#
# 输出：4
#
# 解释： 包含 3 个叶节点树结构有两种，列举如下： 满足条件的组合有四种情况： 当结构为下图（1）时：叶子节点的值为 [3,3,21] 或 [3,3,21]，得到的整数为 11139139912199。 当结构为下图（2）时：叶子节点的值为 [21,3,3] 或 [21,3,3]，得到的整数为 11219113913999。image.png
#
# 提示：
#
# 1 <= gem.length <= 9
# 0 <= gem[i] <= 10^9
# 1 <= p <= 10^9，保证 p 为素数。
# 0 <= target < p
# 存在 2 组 gem.length == 9 的用例

from leetcode.allcode.competition.mypackage import *

class Solution:
    def treeOfInfiniteSouls(self, gem: List[int], p: int, target: int) -> int:
        n = len(gem)

        # 预处理 10 的正负幂次
        M = 120
        ten = [1] * M
        inv10 = [1] * M
        a1, a2 = 10, pow(10, p - 2, p)
        for i in range(1, M):
            ten[i] = ten[i - 1] * a1 % p
            inv10[i] = inv10[i - 1] * a2 % p

        subs = defaultdict(list)  # 一个状态的所有子集
        for i in range((1 << n)):
            sub = i
            while sub:
                # 处理 sub 的逻辑
                sub = (sub - 1) & i
                subs[i].append(sub)
        # print(1)

        L = [0] * (1 << n)  # 一个状态对应的字符串长度
        pos = {}  # 叶子节点在字符串中对应的数字  1gem[i]9
        for i, num in enumerate(gem):
            state = 1 << i
            L[state] = len(str(num)) + 2
            pos[state] = (ten[L[state] - 1] + num * 10 + 9) % p

        # 记录每个状态bit_count
        k = [0] * (1<<n)
        for state in range(1,1 << n):
            k[state] = state.bit_count()
            if k[state] > 1:
                s1 = state & (state - 1)  # 删除最小元素 是 state 的一个子集，state1 一定已经计算出来了
                L[state] = L[s1] + L[s1 ^ state] + 2  # s1 和 s1 ^ state 是 state 的两个子集，把他们合并，只需一个中间节点就可以把他们连起来

        cnt = [Counter() for _ in range(1 << n)]  # 代表，状压state下，子树序列化得到z值有 dp[state][z] 种情况

        def dfs1(st):
            # 计算 cnt[st] 下的所有可能的z值的计数
            # z 是st序列化之后的value值MOD(p)
            if cnt[st]:  # 已经计算过
                return

            if st in pos:  # 叶子节点
                cnt[st][pos[st]] += 1
                return

            for left in subs[st]:
                right = left ^ st

                dfs1(left)
                dfs1(right)
                for k1, v1 in cnt[left].items():
                    for k2, v2 in cnt[right].items():
                        # 拼接出 1(left)(right)9
                        k = (ten[L[left] + L[right] + 1] + k1 * ten[L[right] + 1] + k2 * 10 + 9) % p
                        cnt[st][k] += v1 * v2  # 这个乘法原理，同时兼顾了 st 下各个叶子节点的全排列场景

        # 10^(lx+ly+1) + x*10^(ly+1) + y*10 + 9 ≡ t (mod p)
        if p in (2, 5):
            if target % p != 9 % p:
                return 0
            dfs1((1 << n) - 1)
            return cnt[(1 << n) - 1][target]



        @cache
        def dfs2(st, t):
            # 状态压缩state子集，满足tgt的方案数
            # 折半搜索
            if st in pos:  # 叶子节点
                return int(pos[st] == t)

            if k[st] <= 6:  # 对于状态很少的分支，不需要折半，直接计算结果
                dfs1(st)
                return cnt[st][t]

            # 分支很大，如果直接用 dfs1(st)， cnt[st] 的第二个维度的数量太多，需要折半
            res = 0
            for left in subs[st]:
                right = left ^ st

                if k[left] > k[right]:
                    # 在小的分支上展开，枚举大的分支
                    dfs1(right)
                    # x = (t - y*10 - 9  - 10^(lx+ly+1))*10^-(ly+1) (mod p)
                    for k2, v2 in cnt[right].items():
                        nt = ((t-(k2*10+9+ten[L[left]+L[right]+1])%p+p)*inv10[L[right]+1]) % p
                        res += dfs2(left,nt)*v2
                else:
                    dfs1(left)
                    # y =(t - x*10^(ly+1) - 9 - 10^(lx+ly+1))*10^-1 (mod p)
                    for k1, v1 in cnt[left].items():
                        nt = ((t - (k1 * ten[L[right] + 1] + 9 + ten[L[left] + L[right] + 1]) % p + p) * inv10[1]) % p
                        res += dfs2(right, nt) * v1
            return res

        ans = dfs2((1 << n) - 1, target)
        dfs2.cache_clear()
        return ans



so = Solution()
print(so.treeOfInfiniteSouls(gem = [3,21,3], p = 7, target = 5))  # 4
print(so.treeOfInfiniteSouls(gem = [2,3], p = 100000007, target = 11391299))  # 1




