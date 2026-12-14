// Solver N-Queens (Walled): backtracking per potongan baris + branch and bound.
#include <cstdlib> // std::abs
#include <string>
#include <utility>
#include <vector>

#include "nqueens.h"

namespace
{

    typedef std::vector<std::pair<int, int>> Papan; // daftar ratu (baris, kolom)

    struct Potongan
    {
        int baris;
        int kiri;
        int kanan;
    };

    struct Pencari
    {
        int n;
        const std::vector<std::string> &grid;
        std::vector<Potongan> potongan;
        Papan ratu;
        std::vector<Papan> terbaik;
        int rekor;

        Pencari(int ukuran, const std::vector<std::string> &g) : n(ukuran), grid(g), rekor(-1) {}

        void buat_potongan()
        {
            for (int r = 0; r < n; r++)
            {
                int c = 0;
                while (c < n)
                {
                    if (grid[r][c] == 'W')
                    {
                        c++;
                    }
                    else
                    {
                        int awal = c;
                        while (c < n && grid[r][c] != 'W')
                            c++;
                        Potongan p;
                        p.baris = r;
                        p.kiri = awal;
                        p.kanan = c - 1;
                        potongan.push_back(p);
                    }
                }
            }
        }

        bool saling_serang(int r1, int c1, int r2, int c2) const
        {
            bool satu_garis = (r1 == r2) || (c1 == c2) || (std::abs(r1 - r2) == std::abs(c1 - c2));
            if (!satu_garis)
                return false;

            int dr = 0, dc = 0;
            if (r2 > r1)
                dr = 1;
            if (r2 < r1)
                dr = -1;
            if (c2 > c1)
                dc = 1;
            if (c2 < c1)
                dc = -1;

            int r = r1 + dr, c = c1 + dc;
            while (r != r2 || c != c2)
            {
                if (grid[r][c] == 'W')
                    return false; // tembok menghalangi
                r += dr;
                c += dc;
            }
            return true;
        }

        // Apakah sel (r,c) aman dari semua ratu yang sudah dipasang?
        bool aman(int r, int c) const
        {
            for (size_t i = 0; i < ratu.size(); i++)
            {
                if (saling_serang(ratu[i].first, ratu[i].second, r, c))
                    return false;
            }
            return true;
        }

        // Batas atas: ratu sekarang + jumlah potongan tersisa yang masih punya sel aman.
        int batas_atas(size_t mulai) const
        {
            int total = (int)ratu.size();
            for (size_t i = mulai; i < potongan.size(); i++)
            {
                for (int c = potongan[i].kiri; c <= potongan[i].kanan; c++)
                {
                    if (aman(potongan[i].baris, c))
                    {
                        total++;
                        break; // cukup satu sel aman, karena potongan ini maksimal 1 ratu
                    }
                }
            }
            return total;
        }

        // Simpan papan saat ini kalau termasuk yang terbaik.
        void catat()
        {
            int jumlah = (int)ratu.size();
            if (jumlah > rekor)
            {
                terbaik.clear(); // rekor baru, buang yang lama
                rekor = jumlah;
                terbaik.push_back(ratu);
            }
            else if (jumlah == rekor)
            {
                terbaik.push_back(ratu); // seri, simpan juga
            }
        }

        void cari(size_t idx)
        {
            // Pangkas: tanpa tanda "=" supaya papan yang seri dengan rekor tetap ditemukan.
            if (batas_atas(idx) < rekor)
                return;

            if (idx == potongan.size())
            {
                catat();
                return;
            }

            const Potongan &p = potongan[idx];

            // Pilihan 1: taruh satu ratu di salah satu sel aman pada potongan ini.
            for (int c = p.kiri; c <= p.kanan; c++)
            {
                if (aman(p.baris, c))
                {
                    ratu.push_back(std::make_pair(p.baris, c));
                    cari(idx + 1);
                    ratu.pop_back(); // batalkan, coba sel berikutnya
                }
            }

            // Pilihan 2: potongan ini dikosongkan.
            cari(idx + 1);
        }
    };

} // namespace

std::vector<std::vector<std::pair<int, int>>> solveWalled(int n, const std::vector<std::string> &grid)
{
    Pencari pencari(n, grid);
    pencari.buat_potongan();
    pencari.cari(0);
    return pencari.terbaik;
}