#include "riwayatwindow.h"
#include "ui_riwayatwindow.h"
#include <QDate>
#include <QTableWidgetItem>
#include <QMessageBox>
#include <fstream>
#include <QFileDialog>

RiwayatWindow::RiwayatWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::RiwayatWindow)
{
    ui->setupUi(this);
    connect(ui->btnNavBeranda, &QPushButton::clicked, this, &RiwayatWindow::toHome);
    connect(ui->btnNavScoresheet, &QPushButton::clicked, this, &RiwayatWindow::toScoresheet);
    connect(ui->btnCariData, &QPushButton::clicked, this, &RiwayatWindow::cariData);
    connect(ui->tabelRiwayat, &QTableWidget::cellClicked, this, &RiwayatWindow::saatTabelDiklik);
    connect(ui->btnResetFilter, &QPushButton::clicked, this, &RiwayatWindow::resetFilter);
    connect(ui->btnUnduhBerkas, &QPushButton::clicked, this, &RiwayatWindow::unduhBerkas);
    ui->dateDari->setDate(QDate::currentDate().addMonths(-1));
    ui->dateSampai->setDate(QDate::currentDate());
}

RiwayatWindow::~RiwayatWindow()
{
    delete ui;
}

void RiwayatWindow::showEvent(QShowEvent *event){
    QMainWindow::showEvent(event);
    muatData();
}

void RiwayatWindow::muatData(){
    ui->comboPemain->clear();
    ui->comboPemain->addItem("Semua Pemain");
    semuaData = cariRiwayatPemain("");
    int jumlah = semuaData.size();

    if (jumlah > 0) {
        QDate tglMin = QDate::fromString(QString::fromStdString(semuaData[0].sesi.tanggal), "yyyy-MM-dd");
        QDate tglMax = tglMin;
        for (int i = 0; i < jumlah; i++) {
            QDate tgl = QDate::fromString(QString::fromStdString(semuaData[i].sesi.tanggal), "yyyy-MM-dd");
            if (tgl.isValid()) {
                if   (!tglMin.isValid() || tgl < tglMin) tglMin = tgl;
                if (!tglMax.isValid() || tgl > tglMax) tglMax = tgl;
            }
        }

        if (tglMin.isValid() && tglMax.isValid()) {
            ui->dateDari->setDate(tglMin);
            ui->dateSampai->setDate(tglMax);
        }
    }
    for (int i = 0; i < jumlah; i++) {
        QString nama = QString::fromStdString(semuaData[i].pemain.nama);
        if (ui->comboPemain->findText(nama) == -1) {
            ui->comboPemain->addItem(nama);
        }
    }
    Data = semuaData;
    tampilkanTabel(Data);
}

void RiwayatWindow::cariData(){
    QString kataKunci = ui->inputCari->text().trimmed().toLower();
    QString pemainDipilih = ui->comboPemain->currentText();
    QDate tglDari = ui->dateDari->date();
    QDate tglSampai = ui->dateSampai->date();
    QString rondeDipilih = ui->comboRonde->currentText();

    Data.clear();

    int jumlah = semuaData.size();
    for(int i = 0; i < jumlah; i++){
        SkorMatch m = semuaData[i];

        QString nama = QString::fromStdString(m.pemain.nama);
        QString klub = QString::fromStdString(m.pemain.klub);
        QString ronde = "RONDE " + QString::number(m.sesi.ronde);
        QDate tgl = QDate::fromString(QString::fromStdString(m.sesi.tanggal), "yyyy-MM-dd");

        bool cocokCari = true;
        if(!kataKunci.isEmpty()){
            bool adaDiNama = nama.toLower().contains(kataKunci);
            bool adaDiKlub = klub.toLower().contains(kataKunci);
            if (!adaDiNama && !adaDiKlub) {
                cocokCari = false;
            }
        }
        bool cocokPemain = true;
        if (pemainDipilih != "Semua Pemain" && nama != pemainDipilih) {
            cocokPemain = false;
        }
        bool cocokTanggal = true;
        if (tgl.isValid()) {
            if (tgl < tglDari || tgl > tglSampai) {
                cocokTanggal = false;
            }
        }
        bool cocokRonde = true;
        if (rondeDipilih != "Semua Ronde" && ronde != rondeDipilih) {
            cocokRonde = false;
        }
        if (cocokCari && cocokPemain && cocokTanggal && cocokRonde) {
            Data.push_back(m);
        }
    }
    tampilkanTabel(Data);
}

void RiwayatWindow::resetFilter(){
    ui->inputCari->clear();
    ui->comboPemain->setCurrentIndex(0);
    ui->comboRonde->setCurrentIndex(0);
    muatData();
}

void RiwayatWindow::tampilkanTabel(const std::vector<SkorMatch> &data){
    ui->tabelRiwayat->setRowCount(0);

    int jumlah = data.size();
    for (int i = 0; i < jumlah; i++) {
        SkorMatch m = data[i];
        ui->tabelRiwayat->insertRow(i);

        ui->tabelRiwayat->setItem(i, 0, new QTableWidgetItem(QString::number(i + 1)));
        ui->tabelRiwayat->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(m.pemain.nama)));
        ui->tabelRiwayat->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(m.pemain.klub)));
        ui->tabelRiwayat->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(m.sesi.tanggal)));
        ui->tabelRiwayat->setItem(i, 4, new QTableWidgetItem("RONDE " + QString::number(m.sesi.ronde)));
        ui->tabelRiwayat->setItem(i, 5, new QTableWidgetItem(QString::number(m.totalPukulan)));
        ui->tabelRiwayat->setItem(i, 6, new QTableWidgetItem("Lihat"));
    }

    ui->lblJumlahNilai->setText(QString::number(jumlah));
}

void RiwayatWindow::saatTabelDiklik(int baris, int kolom)
{
    if (kolom == 6) {
        tampilkanRincian(baris);
    }
}

void RiwayatWindow::tampilkanRincian(int indexData){
    int jumlah = Data.size();
    if(indexData < 0 || indexData >= jumlah){
        return;
    }
    SkorMatch m = Data[indexData];

    QString rincianGate = "";
    for (int g = 0; g < 12; g++){
        rincianGate += "Gate " + QString::number(g+1) + ": " + QString::number(m.pukulan[g]);
        if ( g % 2 == 0){
            rincianGate += " | ";
        }else{
            rincianGate += "\n";
        }
    }
    QString isi = "";
    isi += "Pemain : " + QString::fromStdString(m.pemain.nama) + "\n";
    isi += "Klub : " + QString::fromStdString(m.pemain.klub) + "\n";
    isi += "Tanggal: " + QString::fromStdString(m.sesi.tanggal) + "\n";
    isi += "Ronde : RONDE " + QString::number(m.sesi.ronde) + "\n";
    isi += "Wasit : " + QString::fromStdString(m.sesi.namaWasit) + "\n\n";
    isi += rincianGate + "\n";
    isi += "Penalti / OB : " + QString::number(m.penalti) + "\n";
    isi += "Gate in One : " + QString::number(m.gateInOne) + "\n";
    isi += "Total Skor : " + QString::number(m.totalPukulan);

    QMessageBox::information(this, "Rincian Skor", isi);
}

void RiwayatWindow::unduhBerkas(){
    std::ifstream fileSumber("data_skor_woodball.csv");
    if (!fileSumber.is_open()) {
        QMessageBox::warning(this, "File Tidak Ditemukan", "Belum ada data skor yang tersimpan");
        return;
    }

    QString tujuan = QFileDialog::getSaveFileName(
        this,
        "Unduh Berkas CSV",
        "riwayat_skor_woodball.csv",
        "CSV Files (*.csv)"
        );

    if (tujuan.isEmpty()) {
        fileSumber.close();
        return;
    }

    if (tujuan.endsWith("/data_skor_woodball.csv")) {
        fileSumber.close();
        QMessageBox::warning(this, "Nama File Sama", "Gunakan nama file lain agar file data utama tidak tertimpa");
        return;
    }

    std::ofstream fileTujuan(tujuan.toStdString());
    if (!fileTujuan.is_open()) {
        fileSumber.close();
        QMessageBox::critical(this, "Gagal", "Gagal menyimpan file CSV.");
        return;
    }

    std::string baris;
    while (std::getline(fileSumber, baris)) {
        fileTujuan << baris << "\n";
    }
    fileSumber.close();
    fileTujuan.close();

    QMessageBox::information(this, "Berhasil", "Berkas CSV berhasil diunduh ke:\n" + tujuan);
}