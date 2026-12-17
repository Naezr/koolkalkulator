#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QButtonGroup>
#include <QAbstractButton>
#include <QLCDNumber>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

enum Action {
    None,
    Plus,
    Minus,
    Multiply,
    Divide
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_NumKeyPress(int);
    void on_ActionKeyPress(int);
    void on_keyDel_released();
    void on_keyDot_released();
    void on_keyEquals_released();
    void on_keyClear_released();

    void on_keySign_released();

private:
    Ui::MainWindow *ui;

    QString inputBuffer = "0";
    QString actionBuffer = "0";
    void renderBuffer(QLCDNumber*, QString&);

    Action currentAction = None;

    QButtonGroup *numKeys = nullptr;
    QButtonGroup *actionKeys = nullptr;
};
#endif // MAINWINDOW_H
