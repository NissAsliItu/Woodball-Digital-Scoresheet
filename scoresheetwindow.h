#ifndef SCORESHEETWINDOW_H
#define SCORESHEETWINDOW_H
#include <QMainWindow>
#include "backend.h"

namespace Ui {
class ScoresheetWindow;
}

class ScoresheetWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit ScoresheetWindow(QWidget *parent = nullptr);
    ~ScoresheetWindow();

signals:
    void toHome();
    void toRiwayat();

private slots:
    void daftarPemain();
    void hitungTotal();
    void simpanData();
    void unduhFile();

private:
    Ui::ScoresheetWindow *ui;
    SkorMatch dataAktif;
    bool pemainTerdaftar = false;
    bool skorTerhitung = false;
    void resetForm();
};

#endif // SCORESHEETWINDOW_H
