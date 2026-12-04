#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPushButton>
#include<QGridLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Calculator");
    resize(360, 500);

    auto *grid = new QGridLayout(centralWidget());
    grid->setSpacing(10);
    grid->setContentsMargins(15, 15, 15, 15);

    grid->addWidget(ui->display, 0, 0, 1, 4);
    grid->addWidget(ui->btn7, 1, 0);
    grid->addWidget(ui->btn8, 1, 1);
    grid->addWidget(ui->btn9, 1, 2);
    grid->addWidget(ui->btndiv, 1, 3);
    grid->addWidget(ui->btn4, 2, 0);
    grid->addWidget(ui->btn5, 2, 1);
    grid->addWidget(ui->btn6, 2, 2);
    grid->addWidget(ui->btnmul, 2, 3);
    grid->addWidget(ui->btn1, 3, 0);
    grid->addWidget(ui->btn2, 3, 1);
    grid->addWidget(ui->btn3, 3, 2);
    grid->addWidget(ui->btnsub, 3, 3);
    grid->addWidget(ui->btnClear, 4, 0);
    grid->addWidget(ui->btn0, 4, 1);
    grid->addWidget(ui->btnequal, 4, 2);
    grid->addWidget(ui->btnadd, 4, 3);

    setStyleSheet(
        "QMainWindow { background-color: #fff0f5; }"
        "QLineEdit { background-color: white; color: #c2185b; "
        "font-size: 32px; font-weight: bold; padding: 12px; "
        "border: 2px solid #f48fb1; border-radius: 12px; }"
        "QPushButton { background-color: #f8bbd0; color: #880e4f; "
        "font-size: 22px; font-weight: bold; min-height: 60px; "
        "border: none; border-radius: 12px; }"
        "QPushButton:hover { background-color: #f48fb1; }"
        "QPushButton:pressed { background-color: #ec407a; color: white; }"
        "#btnadd, #btnsub, #btnmul, #btndiv, #btnequal, #btnClear "
        "{ background-color: #ec407a; color: white; }"
        "#btnadd:hover, #btnsub:hover, #btnmul:hover, "
        "#btndiv:hover, #btnequal:hover, #btnClear:hover "
        "{ background-color: #d81b60; }"
        );
    ui->display->setText("0");

    QList<QPushButton*> digits = {
        ui->btn0, ui->btn1, ui->btn2, ui->btn3, ui->btn4,
        ui->btn5, ui->btn6, ui->btn7, ui->btn8, ui->btn9
    };

    for (QPushButton *btn : digits) {
        connect(btn, &QPushButton::clicked, this, [=]() {
            QString current = ui->display->text();
            if (current == "0" || current == "Error")
                current = "";
            ui->display->setText(current + btn->text());
        });
    }

    QList<QPushButton*> ops = {
        ui->btnadd, ui->btnsub, ui->btnmul, ui->btndiv
    };

    for (QPushButton *btn : ops) {
        connect(btn, &QPushButton::clicked, this, [=]() {
            QString current = ui->display->text();
            QString op = btn->text();
            if (op == "X" || op == "x") op = "*";
            ui->display->setText(current + op);
        });
    }

    connect(ui->btnClear, &QPushButton::clicked, this, [=]() {
        ui->display->setText("0");
        ui->display->setAlignment(Qt::AlignRight);
    });

    connect(ui->btnequal, &QPushButton::clicked, this, [=]() {
        QString expr = ui->display->text();
        QString op;
        int pos = -1;
        for (int i = 1; i < expr.length(); i++) {
            if (expr[i] == '+' || expr[i] == '-' ||
                expr[i] == '*' || expr[i] == '/') {
                op = expr[i];
                pos = i;
                break;
            }
        }
        if (pos == -1) return;

        double a = expr.left(pos).toDouble();
        double b = expr.mid(pos + 1).toDouble();
        double result = 0;

        if (op == "+") result = a + b;
        else if (op == "-") result = a - b;
        else if (op == "*") result = a * b;
        else if (op == "/") {
            if (b == 0) {
                ui->display->setText("Error");
                return;
            }
            result = a / b;
        }
        ui->display->setText(QString::number(result));
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}