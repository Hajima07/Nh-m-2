#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
using namespace std;

const int MAXN = 50, MAXQ = 10000;

struct TrangThai {
    int tg, quy, thuyen, cha;
};

int n, k, soBuoc = 0;
int dau = 0, cuoi = 0;
int duongDi[MAXQ];
bool daTham[MAXN + 1][MAXN + 1][2];
TrangThai q[MAXQ];

// 1. Ham kiem tra trang thai hop le
bool hopLe(int tgT, int quyT) {
    int tgP = n - tgT, quyP = n - quyT;
    if (tgT < 0 || quyT < 0 || tgP < 0 || quyP < 0) return false;
    if ((tgT > 0 && quyT > tgT) || (tgP > 0 && quyP > tgP)) return false;
    return true;
}

// 2. Ham sinh trang thai moi va day vao hang doi
void sinhTrangThaiMoi(int idx) {
    TrangThai cur = q[idx];
    int dauHuong = (cur.thuyen == 1) ? -1 : 1;

    for (int tg = 0; tg <= k; tg++) {
        for (int quy = 0; quy <= k; quy++) {
            if (tg + quy < 1 || tg + quy > k || (tg > 0 && quy > tg)) continue;

            int tgMoi = cur.tg + dauHuong * tg;
            int quyMoi = cur.quy + dauHuong * quy;
            int thuyenMoi = 1 - cur.thuyen;

            if (hopLe(tgMoi, quyMoi) && !daTham[tgMoi][quyMoi][thuyenMoi]) {
                daTham[tgMoi][quyMoi][thuyenMoi] = true;
                q[cuoi++] = {tgMoi, quyMoi, thuyenMoi, idx};
            }
        }
    }
}

// 3. Ham BFS tim so chuyen it nhat
bool bfs() {
    memset(daTham, false, sizeof(daTham));
    dau = 0;
    cuoi = 0;
    q[cuoi++] = {n, n, 1, -1};
    daTham[n][n][1] = true;

    while (dau < cuoi) {
        int idx = dau++;
        if (q[idx].tg == 0 && q[idx].quy == 0 && q[idx].thuyen == 0) {
            for (int i = idx; i != -1; i = q[i].cha) duongDi[soBuoc++] = i;
            return true;
        }
        sinhTrangThaiMoi(idx);
    }
    return false;
}

int main() {
    ifstream fin("intest1.txt");
    ofstream fout("outtest1.txt");

    if (!fin.is_open() || !fout.is_open()) {
        cout << "Khong mo duoc file!";
        return 1;
    }

    if (!(fin >> n >> k) || n < 1 || n > MAXN || k < 2) {
        fout << "Du lieu khong hop le!";
    } else if (!bfs()) {
        fout << "Khong tim duoc cach qua song an toan!\n";
    } else {
        fout << "TRANG THAI QUA SONG NHA TRUYEN GIAO VA QUY\n\n"
             << left << setw(10) << "CHUYEN"
             << setw(12) << "TRAI(TG)" << setw(12) << "TRAI(QUY)"
             << setw(12) << "PHAI(TG)" << setw(12) << "PHAI(QUY)"
             << setw(15) << "THUYEN\n"
             << "-------------------------------------------------------------------------\n";

        for (int i = soBuoc - 1, chuyen = 0; i >= 0; i--, chuyen++) {
            TrangThai t = q[duongDi[i]];
            fout << left << setw(10) << chuyen
                 << setw(12) << t.tg << setw(12) << t.quy
                 << setw(12) << (n - t.tg) << setw(12) << (n - t.quy)
                 << setw(15) << (t.thuyen ? "Bo Trai" : "Bo Phai") << '\n';
        }
        fout << "\nTong so chuyen it nhat: " << soBuoc - 1 << '\n';
    }

    fin.close();
    fout.close();
    return 0;
}
