#ifndef RIWAYATWINDOW_H
#define RIWAYATWINDOW_H

#include <QMainWindow>
#include <QShowEvent>
#include <vector>
#include "backend.h"

namespace Ui {
class RiwayatWindow;
}

class RiwayatWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit RiwayatWindow(QWidget *parent = nullptr);
    ~RiwayatWindow();

signals:
    void toHome();
    void toScoresheet();

protected:
    void showEvent(QShowEvent *event) override;

private slots:
    void cariData();
    void resetFilter();
    void saatTabelDiklik(int baris, int kolom);
    void unduhBerkas();

private:
    Ui::RiwayatWindow *ui;
    std::vector<SkorMatch> semuaData;
    std::vector<SkorMatch> Data;
    void muatData();
    void tampilkanTabel(const std::vector<SkorMatch> &data);
    void tampilkanRincian (int index);
};

#endif // RIWAYATWINDOW_H
