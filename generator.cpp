#include <algorithm>
#include <cmath>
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

static double clamp(double x, double lo, double hi) {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

static double round2(double x) {
    return std::round(x * 100.0) / 100.0;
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
        double demandFactor = clamp((kebutuhan - 900.0) / (4500.0 - 900.0), 0.0, 1.0);

        double volume = volBase(rng) * noiseVol(rng);
        double supplyGap = (0.55 + 0.75 * unit(rng)) * kebutuhan;
        if (unit(rng) < 0.35) {
            volume = supplyGap;
        } else {
            volume = volume * (1.05 - 0.35 * demandFactor) + (unit(rng) - 0.5) * 250.0;
        }
        volume = clamp(volume, 0.0, 1e12);

        double kualitas = kualitasBase(rng) + noiseKualitas(rng);
        double kont = kontBase(rng) + noiseKont(rng);
        double continuityPressure = volume / (kebutuhan + 1.0);
        if (continuityPressure < 0.8) {
            kont -= (0.8 - continuityPressure) * 6.0;
            kualitas -= (0.8 - continuityPressure) * 8.0;
        } else if (continuityPressure > 1.1) {
            kont += (continuityPressure - 1.1) * 2.0;
            kualitas += (continuityPressure - 1.1) * 2.0;
        }
        double jarak = std::max(0.1, jarakBase(rng) + noiseJarak(rng) + demandFactor * 2.0);

        r.volumeTersedia = round2(volume);
        r.indeksKualitas = round2(clamp(kualitas, 0.0, 100.0));
        r.kontinuitas = round2(clamp(kont, 0.0, 24.0));
        r.kebutuhan = round2(clamp(kebutuhan, 0.0, 1e12));
        r.jarak = round2(jarak);
        records.push_back(r);
    }

    if (records.size() >= 8) {
        records[0].kontinuitas = 24.00;
        records[0].indeksKualitas = 98.00;
        records[1].kontinuitas = 0.00;
        records[1].volumeTersedia = 500.00;
        records[2].kebutuhan = 1000.00;
        records[2].volumeTersedia = 1500.00;
        records[3].kebutuhan = 4800.00;
        records[3].volumeTersedia = 600.00;
        records[4].jarak = 0.10;
        records[5].jarak = 14.50;
        for (int i = 6; i <= 7; ++i) {
            records[i].volumeTersedia = 2000.00;
            records[i].indeksKualitas = 70.00;
            records[i].kontinuitas = 12.00;
            records[i].kebutuhan = 2500.00;
            records[i].jarak = 5.00;
        }
        for (auto &r : records) {
            r.volumeTersedia = round2(clamp(r.volumeTersedia, 0.0, 1e12));
            r.indeksKualitas = round2(clamp(r.indeksKualitas, 0.0, 100.0));
            r.kontinuitas = round2(clamp(r.kontinuitas, 0.0, 24.0));
            r.kebutuhan = round2(clamp(r.kebutuhan, 0.0, 1e12));
            r.jarak = round2(clamp(r.jarak, 0.0, 1e12));
        }
    }

    for (std::size_t i = 0; i + 1 < records.size(); ++i) {
        for (std::size_t j = i + 1; j < records.size(); ++j) {
            if (records[i].id == records[j].id) {
                std::cerr << "ERROR: duplicate ID detected\n";
                return 2;
            }
        }
    }

    const std::string outPath = "data.csv";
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
