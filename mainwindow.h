#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE
class ScoresheetWindow;
class RiwayatWindow;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void bukaHomeWindow();
    void bukaScoresheetWindow();
    void bukaRiwayatWindow();

private:
    Ui::MainWindow *ui;
    ScoresheetWindow *scoresheetWin = nullptr;
    RiwayatWindow *riwayatWin = nullptr;
};
#endif // MAINWINDOW_H
