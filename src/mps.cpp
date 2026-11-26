#include "mps.hpp"
#include <algorithm>
#include <cassert>

// 重建 
void reconstruct_from_choice(int i, int j,
                             const std::unordered_map<long long,int>& choice,
                             std::vector<Chord>& out) {
    if (i >= j) return;
    auto it = choice.find(pack_key(i,j));
    if (it == choice.end()) return;              
    int mark = it->second;
    if (mark == -1) {
        reconstruct_from_choice(i, j-1, choice, out);
    } else {
        out.emplace_back(mark, j);
        reconstruct_from_choice(i, mark-1, choice, out);
        reconstruct_from_choice(mark+1, j-1, choice, out);
    }
}




// Top-Down 
int TD_mps_lookup(int i, int j, int N,
                  const std::vector<int>& mate,
                  std::unordered_map<long long,int>& memo,
                  std::unordered_map<long long,int>& choice,
                  std::vector<std::pair<int,int>>* trace) {
    if (i >= j) return 0;
    long long k = pack_key(i,j);
    auto it = memo.find(k);
    if (it != memo.end()) return it->second;

    if (trace) trace->emplace_back(i, j);       // TD 定義：第一次計算時記錄

    int m = mate[j];
    int res, mark;
    if (m < i || m > j) {                       // chord(j,m) 不在區間
        res  = TD_mps_lookup(i, j-1, N, mate, memo, choice, trace);
        mark = -1;
    } else if (m == i) {                        // 一定要取 (i,j)
        res  = 1 + TD_mps_lookup(i+1, j-1, N, mate, memo, choice, trace);
        mark = i;
    } else {                                    // i < m < j：取或不取
        int notake = TD_mps_lookup(i, j-1, N, mate, memo, choice, trace);
        int take   = TD_mps_lookup(i, m-1, N, mate, memo, choice, trace)
                   + 1
                   + TD_mps_lookup(m+1, j-1, N, mate, memo, choice, trace);
        if (notake >= take) { res = notake; mark = -1; }
        else                { res = take;   mark = m;  }
    }
    memo.emplace(k, res);
    choice.emplace(k, mark);
    return res;
}

int TD_mps(int N, const std::vector<int>& mate,
           std::vector<std::pair<int,int>>* trace,
           std::vector<Chord>& sol) {
    std::unordered_map<long long,int> memo;
    std::unordered_map<long long,int> choice;
    memo.reserve(2u * N); choice.reserve(2u * N);

    int ans = TD_mps_lookup(0, N-1, N, mate, memo, choice, trace);

    sol.clear();
    reconstruct_from_choice(0, N-1, choice, sol);
    return ans;
}

// Bottom-Up 
int BU_mps(int N, const std::vector<int>& mate,
           std::vector<std::pair<int,int>>* trace,
           std::vector<Chord>& sol) {
    std::unordered_map<long long,int> dp;     // 稀疏 DP
    std::unordered_map<long long,int> choice; // 重建資訊
    dp.reserve(3u * N); choice.reserve(3u * N);

    // 長度由小到大
    for (int len = 1; len < N; ++len) {
        for (int i = 0; i + len < N; ++i) {
            int j = i + len;
            int m = mate[j];

            int best, mark;
            if (m < i || m > j) {
                best = dp[pack_key(i, j-1)];
                mark = -1;
            } else if (m == i) {
                best = 1 + (i+1 <= j-1 ? dp[pack_key(i+1, j-1)] : 0);
                mark = i;
            } else {
                int notake = dp[pack_key(i, j-1)];
                int left   = (i <= m-1 ? dp[pack_key(i, m-1)] : 0);
                int right  = (m+1 <= j-1 ? dp[pack_key(m+1, j-1)] : 0);
                int take   = left + 1 + right;
                if (notake >= take) { best = notake; mark = -1; }
                else 
                               { best = take;   mark = m;  }
            }

            if (trace) trace->emplace_back(i, j);     // BU 定義：第一次被賦值時記錄
            dp.emplace(pack_key(i,j), best);
            choice.emplace(pack_key(i,j), mark);
        }
    }

    int ans = (N >= 2) ? dp[pack_key(0, N-1)] : 0;
    sol.clear();
    reconstruct_from_choice(0, N-1, choice, sol);
    return ans;
}
