// Solver N-Queens (Holes) sederhana dengan backtracking, untuk N = 4 sampai 12.
// Grid: '.' = sel kosong, 'H' = lubang (ratu tidak boleh berdiri di lubang, tapi serangan tetap menembus lubang).
// Hasil: setiap solusi adalah vector<int> berisi N angka, solusi[r] = kolom ratu di baris r.
#include <cstdlib> // abs
#include <string>
#include <vector>

#include "nqueens.h"

namespace
{

    // Apakah ratu BOLEH ditaruh di (baris, kolom), jika baris 0..baris-1 sudah terisi (lihat cols)?
    bool bolehDitaruh(const std::vector<std::string> &grid, const std::vector<int> &cols, int baris, int kolom)
    {
        // Tidak boleh di lubang.
        if (grid[baris][kolom] == 'H')
        {
            return false;
        }

        // Bandingkan dengan semua ratu di baris-baris sebelumnya.
        for (int r = 0; r < baris; r++)
        {
            // Kolom yang sama?
            if (cols[r] == kolom)
            {
                return false;
            }
            // Diagonal yang sama? (selisih baris == selisih kolom)
            if (baris - r == std::abs(cols[r] - kolom))
            {
                return false;
            }
        }
        return true;
    }

    // Mengisi baris ke-"baris", lalu baris berikutnya, dst. (rekursif).
    void isiBaris(int n, const std::vector<std::string> &grid, std::vector<int> &cols, int baris,
                  std::vector<std::vector<int>> &solutions)
    {
        // Semua baris sudah terisi -> ini satu solusi lengkap.
        if (baris == n)
        {
            solutions.push_back(cols);
            return;
        }

        // Coba setiap kolom di baris ini.
        for (int kolom = 0; kolom < n; kolom++)
        {
            if (bolehDitaruh(grid, cols, baris, kolom))
            {
                cols[baris] = kolom;                           // taruh ratu
                isiBaris(n, grid, cols, baris + 1, solutions); // lanjut ke baris berikutnya
                                                               // Kalau gagal / sudah selesai, otomatis lanjut mencoba kolom lain (mundur = backtrack).
            }
        }
    }

} // namespace

std::vector<std::vector<int>> solveHoles(int n, const std::vector<std::string> &grid)
{
    std::vector<std::vector<int>> solutions;
    std::vector<int> cols(n, 0);
    isiBaris(n, grid, cols, 0, solutions);
    return solutions;
}