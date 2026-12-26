#include "backend.h"
#include <fstream>
#include <sstream>
#include <cctype>
#include <cstdio>

using namespace std;

const string csvName = "data_skor_woodball.csv";

string trim(const string &text)
{
    int awal = 0;
    int akhir = (int)text.size();

    while (awal < akhir && isspace((unsigned char)text[awal]))
        awal++;
    while (akhir > awal && isspace((unsigned char)text[akhir - 1]))
        akhir--;

    return text.substr(awal, akhir - awal);
}

string hurufKecil(const string &text)
{
    string hasil = text;
    for (char &c : hasil)
        c = (char)tolower((unsigned char)c);
    return hasil;
}

vector<string> bagiCSV(const string &baris)
{
    vector<string> kolom;
    stringstream stream(baris);
    string nilai;

    while (getline(stream, nilai, ','))
        kolom.push_back(nilai);

    return kolom;
}

bool ubahKeAngka(const string &teks, int &angka)
{
    try {
        size_t jumlahKarakter;
        angka = stoi(teks, &jumlahKarakter);
        return jumlahKarakter == teks.size();
    } catch (...) {
        return false;
    }
}

bool inputDataPemain(Pemain &pemain, SesiMatch &sesi,
    const string &nama, const string &klub,
    const string &tanggal, int ronde, const string &wasit)
{
    pemain.nama = trim(nama);
    pemain.klub = trim(klub);
    sesi.tanggal = trim(tanggal);
    sesi.ronde = ronde < 1 ? 1 : ronde;
    sesi.namaWasit = trim(wasit);

    if (pemain.nama.empty() || pemain.klub.empty() || sesi.tanggal.empty())
        return false;
    if (sesi.namaWasit.empty())
        sesi.namaWasit = "-";
    return true;
}

bool inputSkorGate(int pukulan[], int &penalti, const int nilaiGate[], int nilaiPenalti)
{
    if (nilaiPenalti < 0)
        return false;

    for (int i = 0; i < 12; ++i) {
        if (nilaiGate[i] < 1)
            return false;
    }

    for (int i = 0; i < 12; ++i)
        pukulan[i] = nilaiGate[i];
    penalti = nilaiPenalti;
    return true;
}

int hitungTotalSkor(const int pukulan[], int penalti, int &gateInOne)
{
    int total = penalti;
    gateInOne = 0;
    for (int i = 0; i < 12; ++i) {
        total += pukulan[i];
        if (pukulan[i] == 1)
            ++gateInOne;
    }
    return total;
}

bool simpanKeCSV(const SkorMatch &data)
{
    ifstream cek(csvName);
    bool baru = !cek.is_open() || cek.peek() == EOF;
    cek.close();

    ofstream file(csvName, ios::app);
    if (!file)
        return false;

    if (baru) {
        file << "Nama_Pemain,Klub,Tanggal,Ronde,G1,G2,G3,G4,G5,G6,G7,G8,G9,G10,G11,G12,"
             << "Penalti,Total Pukulan,Gate in One,Nama Wasit\n";
    }
    file << data.pemain.nama << ',' << data.pemain.klub << ','
         << data.sesi.tanggal << ',' << data.sesi.ronde;
    for (int i = 0; i < 12; ++i)
        file << ',' << data.pukulan[i];
    file << ',' << data.penalti << ',' << data.totalPukulan << ','
         << data.gateInOne << ',' << data.sesi.namaWasit << '\n';
    file.close();
    return true;
}

vector<SkorMatch> cariRiwayatPemain(const string &namaCari)
{
    vector<SkorMatch> hasil;
    string namaDicari = hurufKecil(trim(namaCari));
    ifstream file(csvName);
    if (!file)
        return hasil;

    string baris;
    getline(file, baris);
    while (getline(file, baris)) {
        vector<string> kolom = bagiCSV(baris);
        if (kolom.size() < 20)
            continue;
        if (!namaDicari.empty() && hurufKecil(kolom[0]) != namaDicari)
            continue;

        SkorMatch data;
        data.pemain.nama = kolom[0];
        data.pemain.klub = kolom[1];
        data.sesi.tanggal = kolom[2];
        bool angkaValid = ubahKeAngka(kolom[3], data.sesi.ronde);
        for (int i = 0; i < 12 && angkaValid; ++i)
            angkaValid = ubahKeAngka(kolom[i + 4], data.pukulan[i]);
        angkaValid = angkaValid && ubahKeAngka(kolom[16], data.penalti);
        angkaValid = angkaValid && ubahKeAngka(kolom[17], data.totalPukulan);
        angkaValid = angkaValid && ubahKeAngka(kolom[18], data.gateInOne);
        if (!angkaValid)
            continue;
        data.sesi.namaWasit = kolom[19];
        hasil.push_back(data);
    }
    file.close();
    return hasil;
}
