#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QMessageBox>
#include <cmath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    numKeys = new QButtonGroup(this);

    numKeys->addButton(ui->key0, 0);
    numKeys->addButton(ui->key1, 1);
    numKeys->addButton(ui->key2, 2);
    numKeys->addButton(ui->key3, 3);
    numKeys->addButton(ui->key4, 4);
    numKeys->addButton(ui->key5, 5);
    numKeys->addButton(ui->key6, 6);
    numKeys->addButton(ui->key7, 7);
    numKeys->addButton(ui->key8, 8);
    numKeys->addButton(ui->key9, 9);

    connect(numKeys, &QButtonGroup::idClicked,
            this, &MainWindow::on_NumKeyPress);

    actionKeys = new QButtonGroup(this);

    actionKeys->addButton(ui->keyPlus,     Plus);
    actionKeys->addButton(ui->keyMinus,    Minus);
    actionKeys->addButton(ui->keyMultiply, Multiply);
    actionKeys->addButton(ui->keyDivide,   Divide);

    connect(actionKeys, &QButtonGroup::idClicked,
            this, &MainWindow::on_ActionKeyPress);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::renderBuffer(QLCDNumber *screen, QString& buffer) {
    int scrLen = screen->digitCount();
    int bufLen = buffer.length();
    if (bufLen > scrLen) buffer.remove(0,1);
    if (bufLen == 0) buffer = "0";
    screen->display(buffer);
}

void MainWindow::on_NumKeyPress(int num)
{
    if (inputBuffer == "0" || inputBuffer == "E") inputBuffer = "";
    inputBuffer += QString::number(num);
    renderBuffer(ui->LCDInput, inputBuffer);
}

void MainWindow::on_keySign_released()
{
    if (inputBuffer == "0" || inputBuffer == "E") inputBuffer = "";
    if (inputBuffer.startsWith("-"))
        inputBuffer.remove(0,1);
    else inputBuffer = "-" + inputBuffer;
    renderBuffer(ui->LCDInput, inputBuffer);
}


void MainWindow::on_keyDel_released()
{
    int bufLen = inputBuffer.length();
    inputBuffer.remove(bufLen-1, 1);
    renderBuffer(ui->LCDInput, inputBuffer);
}

void MainWindow::on_keyDot_released()
{
    if (inputBuffer.endsWith('.')) return;
    inputBuffer += ".";
    renderBuffer(ui->LCDInput, inputBuffer);
}

void MainWindow::on_ActionKeyPress(int key)
{
    currentAction = static_cast<Action>(key);

    if      (currentAction == Plus)     ui->actionLabel->setText("+");
    else if (currentAction == Minus)    ui->actionLabel->setText("-");
    else if (currentAction == Multiply) ui->actionLabel->setText("x");
    else if (currentAction == Divide)   ui->actionLabel->setText("/");

    actionBuffer = inputBuffer;
    inputBuffer  = "";
    renderBuffer(ui->LCDInput,  inputBuffer);
    renderBuffer(ui->LCDAction, actionBuffer);
}

void MainWindow::on_keyEquals_released()
{
    if (currentAction == None) return;

    double a = actionBuffer.toDouble(nullptr);
    double b = inputBuffer.toDouble(nullptr);
    double ans = 0;
    bool isZeroDivision = false;

    if      (currentAction == Plus)     ans = a + b;
    else if (currentAction == Minus)    ans = a - b;
    else if (currentAction == Multiply) ans = a * b;
    else if (currentAction == Divide) {
        if (std::abs(b) <= 1e-9) isZeroDivision = true;
        else ans = a / b;
    }

    actionBuffer = "";
    inputBuffer = (!isZeroDivision
        ? QString::number(ans)
        : "E"
    );

    if (isZeroDivision)
        QMessageBox::warning(this, tr("Вы перманентно забанены"), tr("Вам пожизненно запрещено использовать Калькулятор"));

    renderBuffer(ui->LCDInput,  inputBuffer);
    renderBuffer(ui->LCDAction, actionBuffer);

    currentAction = None;
    ui->actionLabel->setText("");
}


void MainWindow::on_keyClear_released()
{
    actionBuffer = "";
    inputBuffer = "";
    renderBuffer(ui->LCDInput,  inputBuffer);
    renderBuffer(ui->LCDAction, actionBuffer);
    currentAction = None;
    ui->actionLabel->setText("");
}



