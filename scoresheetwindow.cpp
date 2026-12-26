#include "scoresheetwindow.h"
#include "ui_scoresheetwindow.h"
#include <QDate>
#include <QMessageBox>
#include <fstream>
#include <QFileDialog>

ScoresheetWindow::ScoresheetWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ScoresheetWindow)
{
    ui->setupUi(this);
    connect(ui->btnNavBeranda, &QPushButton::clicked, this, &ScoresheetWindow::toHome);
    connect(ui->btnNavRiwayatSkor, &QPushButton::clicked, this, &ScoresheetWindow::toRiwayat);

    ui->GateinOnebox->setReadOnly(true);
    ui->Totalskorbox->setReadOnly(true);
    ui->Tanggal->setDate(QDate::currentDate());

    connect(ui->btndaftarpemain, &QPushButton::clicked, this, &ScoresheetWindow::daftarPemain);
    connect(ui->btnHitungtotal, &QPushButton::clicked, this, &ScoresheetWindow::hitungTotal);
    connect(ui->btnSimpandata, &QPushButton::clicked, this, &ScoresheetWindow::simpanData);
    connect(ui->btnUnduhBerkas, &QPushButton::clicked, this, &ScoresheetWindow::unduhFile);

}
ScoresheetWindow::~ScoresheetWindow()
{
    delete ui;
}

void ScoresheetWindow::daftarPemain(){
    std::string nama = ui->Nama->text().toStdString();
    std::string klub = ui->Klub->text().toStdString();
    std::string tanggal = ui->Tanggal->date().toString("yyyy-MM-dd").toStdString();
    int ronde = ui->Ronde->currentIndex() + 1;
    std::string wasit = ui->Wasit->text().toStdString();

    bool berhasil = inputDataPemain(dataAktif.pemain, dataAktif.sesi, nama, klub, tanggal, ronde, wasit);

    if (!berhasil){
        pemainTerdaftar = false;
        QMessageBox::warning(this, "Data kurang lengkap", "Nama Pemain, klub dan Tanggal harus diisi");
        return;
    }

    pemainTerdaftar = true;
    QMessageBox::information(this, "Data Terdaftar", "Berhasil");
}

void ScoresheetWindow::hitungTotal(){
    int nilaiGate[12] = {
        ui->Gate1box->value(), ui->Gate2box->value(), ui->Gate3box->value(),
        ui->Gate4box->value(), ui->Gate5box->value(), ui->Gate6box->value(),
        ui->Gate7box->value(), ui->Gate8box->value(), ui->Gate9box->value(),
        ui->Gate10box->value(), ui->Gate11box->value(), ui->Gate12box->value(),
    };
    int nilaipenalti = ui->obbox->value();

    bool valid = inputSkorGate(dataAktif.pukulan, dataAktif.penalti, nilaiGate, nilaipenalti);
    if(!valid){
        skorTerhitung = false;
        QMessageBox::warning(this, "Skor Tidak Valid", "Semua Skor Gate 1-12 Harus Terisi");

        return;
    }

    dataAktif.totalPukulan = hitungTotalSkor(dataAktif.pukulan, dataAktif.penalti, dataAktif.gateInOne);

    ui->GateinOnebox->setValue(dataAktif.gateInOne);
    ui->Totalskorbox->setValue(dataAktif.totalPukulan);
    skorTerhitung = true;
}

void ScoresheetWindow::simpanData(){
    if(!pemainTerdaftar){
        QMessageBox::warning(this, "Belum ada Pemain", "Klik Daftar Pemain");
        return;
    }

    if(!skorTerhitung){
        QMessageBox::warning(this, "Skor Belum Dihitung", "Klik Hitung Total");
        return;
    }

    if(simpanKeCSV(dataAktif)){
        QMessageBox::information(this, "Tersimpan", "Data berhasil disimpan ke data_skor_woodball.csv");
        resetForm();
    }else{
        QMessageBox::critical(this, "Gagal Menyimpan", "File CSV gagal");
    }
}

void ScoresheetWindow::unduhFile(){
    std::ifstream fileSumber("data_skor_woodball.csv");
    if (!fileSumber.is_open()) {
        QMessageBox::warning(this, "File Tidak Ditemukan", "Klik Simpan Data");
        return;
    }
    QString tujuan = QFileDialog::getSaveFileName(
        this,"Unduh File CSV","laporan_skor_woodball.csv","CSV Files (*.csv)");

    if (tujuan.isEmpty()) {
        fileSumber.close();
        return;
    }

    if (tujuan.endsWith("/data_skor_woodball.csv")) {
        fileSumber.close();
        QMessageBox::warning(this, "Nama File Sama", "Ganti Nama File Agar Tidak Tertimpa.");
        return;
    }

    std::ofstream fileTujuan(tujuan.toStdString());
    if (!fileTujuan.is_open()) {
        fileSumber.close();
        QMessageBox::critical(this, "Gagal", "Gagal menyimpan file CSV.");
        return;
    };

    std::string baris;
    while (std::getline(fileSumber, baris)) {
        fileTujuan << baris << "\n";
    }

    fileSumber.close();
    fileTujuan.close();

    QMessageBox::information(this, "Berhasil", "File CSV terunduh di:\n" + tujuan);
}

void ScoresheetWindow::resetForm(){
    ui->Nama->clear();
    ui->Klub->clear();

    QSpinBox *gates[12] = {
        ui->Gate1box,  ui->Gate2box,  ui->Gate3box,
        ui->Gate4box,  ui->Gate5box,  ui->Gate6box,
        ui->Gate7box,  ui->Gate8box,  ui->Gate9box,
        ui->Gate10box, ui->Gate11box, ui->Gate12box
    };
    for(int i = 0; i < 12; i++){
        gates[i]->setValue(0);
    }

    ui->obbox->setValue(0);
    ui->GateinOnebox->setValue(0);
    ui->Totalskorbox->setValue(0);

    SkorMatch kosong;
    dataAktif = kosong;
    pemainTerdaftar = false;
    skorTerhitung = false;
}