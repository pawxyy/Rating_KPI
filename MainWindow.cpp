

#include "MainWindow.h"

#include <QApplication>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>

MainWindow::MainWindow(QWidget *parent) {

    QVBoxLayout *column = new QVBoxLayout();
    QHBoxLayout *headerLayout = new QHBoxLayout();
    subjectsListLayout = new QVBoxLayout();
    extraListLayout = new QVBoxLayout();
    QLabel *title = new QLabel("Subjects");
    QLabel *title_sub = new QLabel("Dob bali");
    QLabel *rating_main = new QLabel("Rating");
    QLabel *rating_sub = new QLabel("Rating dob");

    QFont font = title->font();
    font.setBold(true);
    font.setPointSize(20);

    title->setFont(font);
    rating_main->setFont(font);
    title_sub->setFont(font);
    rating_sub->setFont(font);
    QHBoxLayout *row = new QHBoxLayout();
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QPushButton *add = new QPushButton("+");
    QPushButton *del = new QPushButton("-");

    add->setStyleSheet("background-color: #67DD0C; color: black;");
    del->setStyleSheet("background-color: #FF499E; color: black;");
    QPushButton *add_sub = new QPushButton("+");
    QPushButton *del_sub = new QPushButton("-");

    add_sub->setStyleSheet("background-color: #49B6FF; color: black;");
    del_sub->setStyleSheet("background-color: #d264b6; color: black;");

    row->addWidget(add);
    row->addWidget(del);
    row->addWidget(add_sub);
    row->addWidget(del_sub);

    headerLayout->addWidget(title);
    headerLayout->addWidget(rating_main);
    headerLayout->addWidget(title_sub);
    headerLayout->addWidget(rating_sub);

    column->addLayout(headerLayout);
    column->addLayout(row);
    column->addLayout(subjectsListLayout);
    column->addLayout(extraListLayout);
    column->addStretch();

    connect(add, &QPushButton::clicked, this, &MainWindow::addSubjectRow);
    connect(add_sub, &QPushButton::clicked, this, &MainWindow::addExtraRow);
    connect(del, &QPushButton::clicked, this, &MainWindow::delSubjectRow);
    connect(del_sub, &QPushButton::clicked, this, &MainWindow::delExtraRow);
    mainLayout->addLayout(column);

}


void MainWindow::addSubjectRow() {
    subjectsListLayout -> addWidget(new QLineEdit("Новый предмет"));
}
void MainWindow::addExtraRow() {
    extraListLayout->addWidget(new QLineEdit("Доп. баллы"));
}
void MainWindow::delSubjectRow() {}
void MainWindow::delExtraRow() {}