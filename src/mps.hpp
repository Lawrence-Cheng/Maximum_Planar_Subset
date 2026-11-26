#pragma once
#include <vector>
#include <utility>
#include <unordered_map>

// 基本型別
using Vertex = int;
using Chord  = std::pair<Vertex, Vertex>;         // (u, v)

// Key 編碼
inline long long pack_key(int i, int j) {
    return (static_cast<long long>(i) << 20) | static_cast<unsigned>(j);
}

// 重建：根據 choice map 還原解；輸出到 out（未排序）
void reconstruct_from_choice(int i, int j,
                             const std::unordered_map<long long,int>& choice,
                             std::vector<Chord>& out);

//Top-Down 版本 

// 遞迴查表：回傳 M(i,j)
// - N: 2n
// - mate[x] = 與 x 相連的端點
// - memo:  稀疏 DP 表
// - choice: 重建資訊：-1=不取(j,k)，>=0=取(k,j)
// - trace: 若非空，於「第一次計算 (memo miss)」時 push_back(i,j)
int TD_mps_lookup(int i, int j, int N,
                  const std::vector<int>& mate,
                  std::unordered_map<long long,int>& memo,
                  std::unordered_map<long long,int>& choice,
                  std::vector<std::pair<int,int>>* trace);

// 封裝：計算 M(0,N-1)；輸出解到 sol（未排序）
int TD_mps(int N, const std::vector<int>& mate,
           std::vector<std::pair<int,int>>* trace,
           std::vector<Chord>& sol);

// Bottom-Up 版本
// 回傳 M(0,N-1)；同時填好 sol（未排序）
// - trace: 若非空，於「第一次被賦值」時 push_back(i,j)
int BU_mps(int N, const std::vector<int>& mate,
           std::vector<std::pair<int,int>>* trace,
           std::vector<Chord>& sol);
