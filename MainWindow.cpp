

#include "MainWindow.h"

#include <QApplication>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>

MainWindow::MainWindow(QWidget *parent) {
    QVBoxLayout *column = new QVBoxLayout();
    QHBoxLayout *columnsLayouts = new QHBoxLayout();
    QHBoxLayout *headerLayout = new QHBoxLayout();
    subjectsListLayout = new QVBoxLayout();
    extraListLayout = new QVBoxLayout();
    QVBoxLayout *leftColumn = new QVBoxLayout();
    leftColumn->addLayout(subjectsListLayout);
    leftColumn->addStretch();

    QVBoxLayout *rightColumn = new QVBoxLayout();
    rightColumn->addLayout(extraListLayout);
    rightColumn->addStretch();

    columnsLayouts->addLayout(leftColumn, 1);
    columnsLayouts->addLayout(rightColumn, 1);

    QLabel *title = new QLabel("Предметы");
    QLabel *title_sub = new QLabel("Доп. баллы");
    QLabel *rating_main = new QLabel("Рейтинг");
    QLabel *rating_sub = new QLabel("Баллы");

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

    QHBoxLayout *bottomRow = new QHBoxLayout();
    QPushButton *calcBut = new QPushButton("Рассчитать");
    calcBut->setFixedWidth(200);
    calcBut->setFixedHeight(100);
    calcBut->setStyleSheet("background-color: #26B84F; color: black;");

    add->setStyleSheet("background-color: #67DD0C; color: black;");
    del->setStyleSheet("background-color: #FF499E; color: black;");
    QPushButton *add_sub = new QPushButton("+");
    QPushButton *del_sub = new QPushButton("-");

    add_sub->setStyleSheet("background-color: #49B6FF; color: black;");
    del_sub->setStyleSheet("background-color: #d264b6; color: black;");

    headerLayout->addWidget(title);
    headerLayout->addWidget(rating_main);
    headerLayout->addWidget(title_sub);
    headerLayout->addWidget(rating_sub);

    bottomRow->addStretch();
    bottomRow->addWidget(calcBut);
    bottomRow->addStretch();

    row->addWidget(add);
    row->addWidget(del);
    row->addWidget(add_sub);
    row->addWidget(del_sub);

    column->addLayout(headerLayout);
    column->addLayout(row);
    column->addLayout(columnsLayouts);
    column->addLayout(bottomRow);

    connect(add, &QPushButton::clicked, this, &MainWindow::addSubjectRow);
    connect(add_sub, &QPushButton::clicked, this, &MainWindow::addExtraRow);
    connect(del, &QPushButton::clicked, this, &MainWindow::delSubjectRow);
    connect(del_sub, &QPushButton::clicked, this, &MainWindow::delExtraRow);
    mainLayout->addLayout(column);

}


void MainWindow::addSubjectRow() {
    auto *rowWidget = new QWidget();
    auto *rowLayout = new QHBoxLayout(rowWidget);
    rowLayout->setContentsMargins(0,0,0,0);

    auto *subjectsListText = new QLineEdit();
    subjectsListText->setPlaceholderText("Новый предмет");
    subjectsListText->setMaximumWidth(200);
    subjectsListText->setFixedHeight(20);
    subjectsListLayout -> addWidget(subjectsListText);

    auto *RatingListText = new QLineEdit();
    RatingListText->setPlaceholderText("Рейтинговый балл");
    RatingListText->setMaximumWidth(150);
    RatingListText->setFixedHeight(20);


    rowLayout->addWidget(subjectsListText);
    rowLayout->addWidget(RatingListText);

    rowLayout->setSpacing(12);
    rowLayout->addStretch();

    subjectsListLayout->addWidget(rowWidget);

}
void MainWindow::addExtraRow() {
    auto *rowWidget = new QWidget();
    auto *rowLayout = new QHBoxLayout(rowWidget);

    rowLayout->setContentsMargins(0,0,0,0);

    auto *extraListText = new QLineEdit();
    extraListText->setPlaceholderText("Активность");
    extraListText->setMaximumWidth(150);
    extraListText->setFixedHeight(20);
    extraListLayout -> addWidget(extraListText);

    auto *extraRatingText = new QLineEdit();
    extraRatingText->setPlaceholderText("Баллы");
    extraRatingText->setMaximumWidth(150);
    extraRatingText->setFixedHeight(20);

    rowLayout->addWidget(extraListText);
    rowLayout->addWidget(extraRatingText);

    rowLayout->setSpacing(12);
    rowLayout->addStretch();

    extraListLayout->addWidget(rowWidget);
}
void MainWindow::delSubjectRow() {}
void MainWindow::delExtraRow() {}