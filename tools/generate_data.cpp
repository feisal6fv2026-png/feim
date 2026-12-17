#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

struct Record {
    std::string id;
    std::string nama;
    double volumeTersedia;
    double indeksKualitas;
    double kontinuitas;
    double kebutuhan;
    double jarak;
    std::string status;
    std::string dataOrigin;
    int seed;
};

static std::string makeId(int n) {
    std::string s = std::to_string(n);
    if (s.size() == 1) s = "0" + s;
    return "K04-" + s;
}

int main() {
    const int kCount = 30;
    const int kSeed = 42;
    std::mt19937 rng(static_cast<unsigned int>(kSeed));

    std::uniform_real_distribution<double> volBase(800.0, 4200.0);
    std::uniform_real_distribution<double> noiseVol(0.85, 1.15);
    std::uniform_real_distribution<double> kualitasBase(45.0, 95.0);
    std::uniform_real_distribution<double> noiseKualitas(-6.0, 6.0);
    std::uniform_real_distribution<double> kontBase(6.0, 24.0);
    std::uniform_real_distribution<double> noiseKont(-2.0, 2.0);
    std::uniform_real_distribution<double> kebutuhanBase(900.0, 4500.0);
    std::uniform_real_distribution<double> noiseKeb(0.85, 1.2);
    std::uniform_real_distribution<double> jarakBase(0.3, 12.0);
    std::uniform_real_distribution<double> noiseJarak(-0.8, 0.8);
    std::uniform_real_distribution<double> unit(0.0, 1.0);

    std::vector<Record> records;
    records.reserve(kCount);

    for (int i = 1; i <= kCount; ++i) {
        Record r;
        r.id = makeId(i);
        r.nama = "Titik_" + std::to_string(i);
        r.dataOrigin = "SYNTHETIC";
        r.seed = kSeed;
        r.status = "VALID";

        double kebutuhan = kebutuhanBase(rng) * noiseKeb(rng);

        double demandFactor = (kebutuhan - 900.0) / (4500.0 - 900.0);
        if (demandFactor < 0.0) demandFactor = 0.0;
        if (demandFactor > 1.0) demandFactor = 1.0;

        double volume = volBase(rng) * noiseVol(rng);
        double supplyGap = (0.55 + 0.75 * unit(rng)) * kebutuhan;
        if (unit(rng) < 0.35) {
            volume = supplyGap;
        } else {
            volume = volume * (1.05 - 0.35 * demandFactor) + (unit(rng) - 0.5) * 250.0;
        }
        if (volume < 0.0) volume = 0.0;

        double kualitas = kualitasBase(rng) + noiseKualitas(rng);
        double kont = kontBase(rng) + noiseKont(rng);

        double continuityPressure = (volume / (kebutuhan + 1.0));
        if (continuityPressure < 0.8) {
            kont -= (0.8 - continuityPressure) * 6.0;
            kualitas -= (0.8 - continuityPressure) * 8.0;
        } else if (continuityPressure > 1.1) {
            kont += (continuityPressure - 1.1) * 2.0;
            kualitas += (continuityPressure - 1.1) * 2.0;
        }

        double jarak = jarakBase(rng) + noiseJarak(rng) + demandFactor * 2.0;
        if (jarak < 0.1) jarak = 0.1;

        if (kualitas < 0.0) kualitas = 0.0;
        if (kualitas > 100.0) kualitas = 100.0;
        if (kont < 0.0) kont = 0.0;
        if (kont > 24.0) kont = 24.0;
        if (kebutuhan < 0.0) kebutuhan = 0.0;

        r.volumeTersedia = std::round(volume * 100.0) / 100.0;
        r.indeksKualitas = std::round(kualitas * 100.0) / 100.0;
        r.kontinuitas = std::round(kont * 100.0) / 100.0;
        r.kebutuhan = std::round(kebutuhan * 100.0) / 100.0;
        r.jarak = std::round(jarak * 100.0) / 100.0;

        records.push_back(r);
    }

    // Deterministic edge-case adjustments (reproducible, seed tetap 42) untuk uji batas/ranking.
    // Tetap 30 record VALID; tidak ada data kosong disamarkan sebagai 0.
    if (records.size() >= 30) {
        // Batas atas kontinuinitas & kualitas tinggi
        records[0].kontinuitas = 24.00;
        records[0].indeksKualitas = 98.00;
        // Batas bawah kontinuinitas (masih VALID)
        records[1].kontinuitas = 0.00;
        records[1].volumeTersedia = 500.00;
        // Defisit nol (kebutuhan terpenuhi)
        records[2].kebutuhan = 1000.00;
        records[2].volumeTersedia = 1500.00;
        // Defisit besar (urgensi tinggi)
        records[3].kebutuhan = 4800.00;
        records[3].volumeTersedia = 600.00;
        // Jarak sangat dekat (cost bagus)
        records[4].jarak = 0.10;
        // Jarak jauh (cost buruk)
        records[5].jarak = 14.50;
        // Dua record dengan nilai identik untuk potensi tie-break pada indikator
        records[6].volumeTersedia = 2000.00; records[6].indeksKualitas = 70.00; records[6].kontinuitas = 12.00;
        records[6].kebutuhan = 2500.00; records[6].jarak = 5.00;
        records[7].volumeTersedia = 2000.00; records[7].indeksKualitas = 70.00; records[7].kontinuitas = 12.00;
        records[7].kebutuhan = 2500.00; records[7].jarak = 5.00;
        // Pastikan tetap dalam rentang valid
        for (auto &rr : records) {
            if (rr.volumeTersedia < 0.0) rr.volumeTersedia = 0.0;
            if (rr.kebutuhan < 0.0) rr.kebutuhan = 0.0;
            if (rr.jarak < 0.0) rr.jarak = 0.0;
            if (rr.indeksKualitas < 0.0) rr.indeksKualitas = 0.0;
            if (rr.indeksKualitas > 100.0) rr.indeksKualitas = 100.0;
            if (rr.kontinuitas < 0.0) rr.kontinuitas = 0.0;
            if (rr.kontinuitas > 24.0) rr.kontinuitas = 24.0;
            rr.volumeTersedia = std::round(rr.volumeTersedia * 100.0) / 100.0;
            rr.indeksKualitas = std::round(rr.indeksKualitas * 100.0) / 100.0;
            rr.kontinuitas = std::round(rr.kontinuitas * 100.0) / 100.0;
            rr.kebutuhan = std::round(rr.kebutuhan * 100.0) / 100.0;
            rr.jarak = std::round(rr.jarak * 100.0) / 100.0;
        }
    }

    for (size_t i = 0; i + 1 < records.size(); ++i) {
        for (size_t j = i + 1; j < records.size(); ++j) {
            if (records[i].id == records[j].id) {
                std::cerr << "ERROR: duplicate ID detected\n";
                return 2;
            }
        }
    }

    const std::string outPath = "data/dataset_synthetic.csv";
    std::ofstream out(outPath);
    if (!out) {
        std::cerr << "ERROR: cannot write " << outPath << "\n";
        return 1;
    }

    out << "id,nama,volume_tersedia_l_per_hari,indeks_kualitas_simulasi_0_100,kontinuitas_jam_per_hari,";
    out << "kebutuhan_air_l_per_hari,jarak_distribusi_km,status,data_origin,seed\n";
    out << std::fixed << std::setprecision(2);
    for (const auto &r : records) {
        out << r.id << ','
            << r.nama << ','
            << r.volumeTersedia << ','
            << r.indeksKualitas << ','
            << r.kontinuitas << ','
            << r.kebutuhan << ','
            << r.jarak << ','
            << r.status << ','
            << r.dataOrigin << ','
            << r.seed << '\n';
    }
    out.close();

    std::cout << "Generated " << records.size() << " records to " << outPath << " (seed=" << kSeed << ")\n";
    return 0;
}
