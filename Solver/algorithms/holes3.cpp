#include <string>
#include <vector>

#include "nqueens.h"

namespace
{

    struct Papan
    {
        int n;
        int semuaKolom;          // n bit bernilai 1, misal n=4 -> 1111
        std::vector<int> lubang; // lubang[r] = bitmask lubang di baris r
        std::vector<int> cols;   // cols[r] = kolom ratu di baris r
    };

    void isiBaris(Papan &p, int baris, int kolomTerlarang, int diagKiri, int diagKanan,
                  std::vector<std::vector<int>> &solutions)
    {
        if (baris == p.n)
        {
            solutions.push_back(p.cols);
            return;
        }

        // Bit 1 = kolom yang masih boleh dipakai di baris ini.
        int boleh = p.semuaKolom & ~(kolomTerlarang | diagKiri | diagKanan | p.lubang[baris]);

        while (boleh != 0)
        {
            int bit = boleh & -boleh; // ambil satu bit 1 paling kanan
            boleh -= bit;             // tandai sudah dicoba

            int kolom = 0; // ubah bit menjadi nomor kolom
            while ((1 << kolom) != bit)
                kolom++;

            p.cols[baris] = kolom;
            // Turun ke baris berikutnya: diagonal kiri bergeser ke kiri, diagonal kanan ke kanan.
            isiBaris(p, baris + 1, kolomTerlarang | bit, ((diagKiri | bit) << 1) & p.semuaKolom, (diagKanan | bit) >> 1,
                     solutions);
        }
    }

} // namespace

std::vector<std::vector<int>> solveHoles(int n, const std::vector<std::string> &grid)
{
    std::vector<std::vector<int>> solutions;

    Papan p;
    p.n = n;
    p.semuaKolom = (1 << n) - 1;
    p.cols.assign(n, 0);
    p.lubang.assign(n, 0);
    for (int r = 0; r < n; r++)
    {
        for (int c = 0; c < n; c++)
        {
            if (grid[r][c] == 'H')
                p.lubang[r] |= (1 << c);
        }
    }

    isiBaris(p, 0, 0, 0, 0, solutions);
    return solutions;
}