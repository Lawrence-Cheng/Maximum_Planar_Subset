#include <bits/stdc++.h>
#include "mps.hpp"

using namespace std;

static bool firstEndpointLess(const Chord& a, const Chord& b) {
    return min(a.first, a.second) < min(b.first, b.second);
}

int main(int argc, char* argv[]) {
    bool needTrace = false;              // 只有指定 --method=td|bu 才印 trace
    bool useTD     = true;               // 預設 TD
    int argi       = 1;

    if (argc >= 4 && strncmp(argv[1], "--method=", 9) == 0) {
        string m = string(argv[1] + 9);
        if (m == "td") { useTD = true;  needTrace = true; }
        else if (m == "bu") { useTD = false; needTrace = true; }
        else {
            cerr << "Unknown method: " << m << "\n";
            cerr << "Usage: ./mps [--method=td|bu] <input> <output>\n";
            return 1;
        }
        argi = 2;
    } else {
        // 未指定 flag → 預設 TD（不印 trace）
        useTD = true;
        needTrace = false;
    }

    if (argc < argi + 2) {
        cerr << "Usage: ./mps [--method=td|bu] <input> <output>\n";
        return 1;
    }

    string inPath  = argv[argi];
    string outPath = argv[argi + 1];

    // 讀檔（格式：2n，接著 n 行 a b；單獨一行 0 作為結束）
    ifstream fin(inPath);
    if (!fin) { cerr << "Cannot open input: " << inPath << "\n"; return 2; }

    int two_n; fin >> two_n;
    if (!fin) { cerr << "Invalid input header\n"; return 2; }
    int n = two_n / 2;

    vector<Chord> chords; chords.reserve(n);
    int a;
    while (fin >> a) {
        // 單獨一行的 0 → 結束:contentReference[oaicite:1]{index=1}
        if (a == 0 && (fin.peek() == '\n' || fin.peek() == EOF)) break;
        int b; fin >> b;
        if (!fin) { cerr << "Invalid chord line\n"; return 2; }
        chords.emplace_back(a, b);
    }

    // 構建 mate[]
    vector<int> mate(two_n, -1);
    for (auto [u, v] : chords) { mate[u] = v; mate[v] = u; }

    // 求解 
    vector<pair<int,int>> trace;       // 只有 needTrace 時才傳入
    vector<Chord> sol;                 // 未排序的重建結果
    int ans = 0;

    if (useTD) ans = TD_mps(two_n, mate, needTrace ? &trace : nullptr, sol);
    else       ans = BU_mps(two_n, mate, needTrace ? &trace : nullptr, sol);

    
    if (needTrace){
        cout << "(" << trace[0].first <<"," <<trace[0].second<< "), " << "(" << trace[1].first <<"," <<trace[1].second<< "), "<< "(" << trace[2].first <<"," <<trace[2].second<< ")"  <<", ..., "<<"("<< trace[trace.size()-1].first <<"," <<trace[trace.size()-1].second<<")"<<endl;
        // cout <<"ans:" << ans << endl;
    }

    // 寫檔：先印最大數量，再列每條弦；依第一端點遞增
    sort(sol.begin(), sol.end(), firstEndpointLess);

    ofstream fout(outPath);
    if (!fout) { cerr << "Cannot open output: " << outPath << "\n"; return 3; }
    fout << ans << "\n";
    for (auto [u, v] : sol) fout << u << " " << v << "\n";

    return 0;
}
