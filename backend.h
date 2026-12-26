#ifndef BACKEND_H
#define BACKEND_H

#include <string>
#include <vector>

struct Pemain {
    std::string nama;
    std::string klub;
};

struct SesiMatch {
    std::string tanggal;
    int ronde = 1;
    std::string namaWasit;
};

struct SkorMatch {
    Pemain pemain;
    SesiMatch sesi;
    int pukulan[12] = {};
    int penalti = 0;
    int totalPukulan = 0;
    int gateInOne = 0;
};

bool inputDataPemain(Pemain &pemain, SesiMatch &sesi,
                     const std::string &nama, const std::string &klub,
                     const std::string &tanggal, int ronde, const std::string &wasit);

bool inputSkorGate(int pukulan[], int &penalti,
                   const int nilaiGate[], int nilaiPenalti);

int hitungTotalSkor(const int pukulan[], int penalti, int &gateInOne);

bool simpanKeCSV(const SkorMatch &data);

std::vector<SkorMatch> cariRiwayatPemain(const std::string &namaCari);

#endif
