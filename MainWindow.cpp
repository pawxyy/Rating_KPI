//
// Created by tomat on 12/8/2026.
//

#include "MainWindow.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent) {

    QVBoxLayout *column = new QVBoxLayout();
    QLabel *title = new QLabel("Subjects");
    QFont font = title->font();
    font.setBold(true);
    font.setPointSize(20);
    title->setFont(font);
    QHBoxLayout *row = new QHBoxLayout();
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QPushButton *add = new QPushButton("+");
    QPushButton *del = new QPushButton("-");


    row->addWidget(add);
    row->addWidget(del);
    column->addWidget(title);
    column->addLayout(row);

    mainLayout->addLayout(column);

}
