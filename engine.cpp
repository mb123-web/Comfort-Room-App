#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include <iomanip>
#include <cmath>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#define EXPORT_FUNC extern "C" EMSCRIPTEN_KEEPALIVE
#else
#define EXPORT_FUNC extern "C"
#endif

// ==========================================
// 1. LOGIKA KEUANGAN HARIAN (DOMPET SANTAI)
// ==========================================
EXPORT_FUNC double hitungSisaAnggaran(double batasHarian, double totalPengeluaran) {
    return batasHarian - totalPengeluaran;
}

EXPORT_FUNC int cekStatusKeuangan(double batasHarian, double totalPengeluaran) {
    if (batasHarian <= 0) return 0;
    double rasio = totalPengeluaran / batasHarian;
    if (rasio <= 0.60) return 1; // 1 = Aman & Nyaman
    if (rasio <= 0.90) return 2; // 2 = Mulai Hemat
    return 3;                    // 3 = Melewati Batas Nyaman
}

// ==========================================
// 2. LOGIKA SIKLUS FOKUS & ISTIRAHAT
// ==========================================
EXPORT_FUNC int hitungTotalMenitFokus(int jumlahSesi, int durasiPerSesi) {
    if (jumlahSesi < 0 || durasiPerSesi < 0) return 0;
    return jumlahSesi * durasiPerSesi;
}

EXPORT_FUNC int rekomendasiIstirahat(int menitFokus) {
    // Setiap 25 menit fokus direkomendasikan 5 menit istirahat mata/tubuh
    return std::max(5, static_cast<int>(std::round(menitFokus * 0.2)));
}

// ==========================================
// 3. SKOR KESEIMBANGAN HARIAN (COMFORT SCORE)
// ==========================================
EXPORT_FUNC int hitungSkorKeseimbangan(int tugasSelesai, int totalTugas, int sesiFokus, bool sudahIstirahatNapas) {
    double skorTugas = (totalTugas > 0) ? (static_cast<double>(tugasSelesai) / totalTugas) * 50.0 : 25.0;
    double skorFokus = std::min(30.0, sesiFokus * 10.0);
    double skorNapas = sudahIstirahatNapas ? 20.0 : 0.0;
    return static_cast<int>(std::round(skorTugas + skorFokus + skorNapas));
}

// ==========================================
// MODE APLIKASI TERMINAL (STANDALONE C++)
// ==========================================
int main() {
    int pilihan = 0;
    double batasHarian = 50000.0;
    std::vector<double> pengeluaran;
    std::vector<std::string> daftarTugas;
    std::vector<bool> statusTugas;

    while (true) {
        std::cout << "\n========================================\n";
        std::cout << "   RUANG NYAMAN - DAILY COMFORT (C++)   \n";
        std::cout << "========================================\n";
        std::cout << "1. Tambah Tugas Harian\n";
        std::cout << "2. Lihat & Selesaikan Tugas\n";
        std::cout << "3. Catat Pengeluaran Harian\n";
        std::cout << "4. Cek Ringkasan Kenyamanan Hari Ini\n";
        std::cout << "5. Keluar\n";
        std::cout << "Pilih menu (1-5): ";

        if (!(std::cin >> pilihan)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        std::cin.ignore();

        if (pilihan == 1) {
            std::string tugas;
            std::cout << "Masukkan tugas ringan hari ini: ";
            std::getline(std::cin, tugas);
            if (!tugas.empty()) {
                daftarTugas.push_back(tugas);
                statusTugas.push_back(false);
                std::cout << "-> Tersimpan dengan tenang.\n";
            }
        } else if (pilihan == 2) {
            if (daftarTugas.empty()) {
                std::cout << "Belum ada tugas. Nikmati waktumu!\n";
                continue;
            }
            for (size_t i = 0; i < daftarTugas.size(); ++i) {
                std::cout << i + 1 << ". [" << (statusTugas[i] ? "v" : " ") << "] " << daftarTugas[i] << "\n";
            }
            std::cout << "Nomor tugas yang selesai (0 untuk batal): ";
            size_t idx;
            std::cin >> idx;
            if (idx > 0 && idx <= daftarTugas.size()) {
                statusTugas[idx - 1] = !statusTugas[idx - 1];
                std::cout << "-> Status tugas diperbarui.\n";
            }
        } else if (pilihan == 3) {
            double nominal;
            std::cout << "Nominal pengeluaran (Rp): ";
            std::cin >> nominal;
            if (nominal > 0) {
                pengeluaran.push_back(nominal);
                double total = std::accumulate(pengeluaran.begin(), pengeluaran.end(), 0.0);
                double sisa = hitungSisaAnggaran(batasHarian, total);
                std::cout << std::fixed << std::setprecision(0);
                std::cout << "-> Total terpakai: Rp " << total << " | Sisa nyaman: Rp " << sisa << "\n";
            }
        } else if (pilihan == 4) {
            int selesai = 0;
            for (bool s : statusTugas) if (s) selesai++;
            double totalUang = std::accumulate(pengeluaran.begin(), pengeluaran.end(), 0.0);
            int skor = hitungSkorKeseimbangan(selesai, daftarTugas.size(), 1, true);

            std::cout << std::fixed << std::setprecision(0);
            std::cout << "\n--- Ringkasan Hari Ini ---\n";
            std::cout << "Tugas Selesai   : " << selesai << " dari " << daftarTugas.size() << "\n";
            std::cout << "Sisa Anggaran   : Rp " << hitungSisaAnggaran(batasHarian, totalUang) << "\n";
            std::cout << "Skor Keseimbangan: " << skor << "/100\n";
        } else if (pilihan == 5) {
            std::cout << "Sampai jumpa! Jangan lupa istirahat.\n";
            break;
        }
    }
    return 0;
}
