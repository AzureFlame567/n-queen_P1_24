#include "nqueens.h"
#include <vector>
#include <utility>
using namespace std;

bool aman(const vector<int>& p, int n, int r, int c) {
    for (int i = 0; i < n; i++) {
        if (i == r || p[i] < 0) continue;
        int d = p[i] - c;
        if (d == 0 || d == r - i || d == i - r) return false;
    }
    return true;
}

void cari(int r, int n, const vector<int>& tetap, vector<int>& p,
          vector<vector<int>>& hasil) {
    if (r == n) { hasil.push_back(p); return; }
    if (tetap[r] >= 0) { cari(r + 1, n, tetap, p, hasil); return; }
    for (int c = 0; c < n; c++) {
        if (aman(p, n, r, c)) {
            p[r] = c;
            cari(r + 1, n, tetap, p, hasil);
            p[r] = -1;
        }
    }
}

vector<vector<int>> solvePreplaced(int n, const vector<pair<int, int>>& pre) {
    vector<vector<int>> hasil;
    vector<int> tetap(n, -1);
    for (const auto& q : pre) tetap[q.first] = q.second;
    vector<int> p = tetap;
    cari(0, n, tetap, p, hasil);
    return hasil;
}
