#include "MainWindow.h"

#include <QApplication>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>

MainWindow::MainWindow(QWidget *parent) {
    QVBoxLayout *column = new QVBoxLayout();
    QHBoxLayout *columnsLayouts = new QHBoxLayout();
    QHBoxLayout *headerLayout = new QHBoxLayout();

    QLabel *title = new QLabel("Дисциплины");
    title->setFixedHeight(40);
    QLabel *title_sub = new QLabel("Дополнительные баллы");
    title_sub->setFixedHeight(40);


    QFont font = title->font();
    font.setBold(true);
    font.setPointSize(20);

    title->setFont(font);
    title_sub->setFont(font);
    QHBoxLayout *row = new QHBoxLayout();
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QPushButton *add = new QPushButton("+");

    QHBoxLayout *bottomRow = new QHBoxLayout();
    QPushButton *calcBut = new QPushButton("Рассчитать");
    calcBut->setFixedWidth(200);
    calcBut->setFixedHeight(100);
    calcBut->setStyleSheet("QPushButton{"
    "background-color: #26B84F;"
    "color: black;"
    "border: none;"
    "border-radius: 12px;"
    "font-size: 18px;"
    "font-weight: bold;"
    "}"
    "QPushButton:hover{"
    "background-color: #219E44;"
    "}"
    "QPushButton:pressed{"
    "background-color: #1B8238;"
    "}");

    calcBut->setCursor(Qt::PointingHandCursor);

    add->setStyleSheet("QPushButton{"
    "background-color: #67DD0C;"
    "color: black;"
    "border: none;"
    "border-radius: 6px;"
    "font-size: 16px;"
    "font-weight: bold;"
    "}"
    "QPushButton:hover{"
    "background-color: #58BD0A;"
    "}"
    "QPushButton:pressed{"
    "background-color: #469608;"
    "}");

    add->setCursor(Qt::PointingHandCursor);

    QPushButton *add_sub = new QPushButton("+");

    add_sub->setStyleSheet("QPushButton{"
    "background-color: #49B6FF;"
    "color: black;"
    "border: none;"
    "border-radius: 6px;"
    "font-size: 16px;"
    "font-weight: bold;"
    "}"
    "QPushButton:hover{"
    "background-color: #3CA1E6;"
    "}"
    "QPushButton:pressed{"
    "background-color: #2E87C4;"
    "}");

    add_sub->setCursor(Qt::PointingHandCursor);

    // скрол
    QScrollArea *subjectsScroll = new QScrollArea();
    subjectsScroll->setWidgetResizable(true);

    QWidget *subjectsContainer = new QWidget();
    subjectsListLayout = new QVBoxLayout(subjectsContainer);
    subjectsListLayout->setAlignment(Qt::AlignTop);
    subjectsScroll->setWidget(subjectsContainer);
    subjectsScroll->setMaximumHeight(320);
    columnsLayouts->addWidget(subjectsScroll, 1);
    ///
    ///
    QScrollArea *extraScroll = new QScrollArea();
    extraScroll->setWidgetResizable(true);
    QWidget *extraContainer = new QWidget();
    extraListLayout = new QVBoxLayout(extraContainer);
    extraListLayout->setAlignment(Qt::AlignTop);
    extraScroll->setWidget(extraContainer);
    extraScroll->setMaximumHeight(320);
    columnsLayouts->addWidget(extraScroll, 1);


    headerLayout->addWidget(title);
    headerLayout->addWidget(title_sub);

    bottomRow->addStretch();
    bottomRow->addWidget(calcBut);
    bottomRow->addStretch();

    row->addWidget(add);
    row->addWidget(add_sub);

    column->addLayout(headerLayout);
    column->addLayout(row);
    column->addLayout(columnsLayouts);
    column->addStretch();
    column->addLayout(bottomRow);

    connect(add, &QPushButton::clicked, this, &MainWindow::addSubjectRow);
    connect(add_sub, &QPushButton::clicked, this, &MainWindow::addExtraRow);
    mainLayout->addLayout(column);
}


void MainWindow::addSubjectRow() {
    auto *rowWidget = new QWidget();
    auto *rowLayout = new QHBoxLayout(rowWidget);
    rowLayout->setContentsMargins(0,0,0,0);

    auto *subjectsListText = new QLineEdit();
    subjectsListText->setPlaceholderText("Новый предмет");
    subjectsListText->setFixedSize(250,30);

    subjectsListLayout -> addWidget(subjectsListText);

    auto *RatingListText = new QLineEdit();
    RatingListText->setPlaceholderText("Балл");
    RatingListText->setFixedSize(115, 30);

    auto *DelRowButton = new QPushButton("×");
    DelRowButton->setFixedSize(22,22);
    DelRowButton->setCursor(Qt::PointingHandCursor);
    DelRowButton->setStyleSheet(
        "QPushButton { background-color: #E5484D; color: black; border: none; border-radius: 4px; font-weight: bold; }"
        "QPushButton:hover { background-color: #C93B40; }"
    );

    connect(DelRowButton, &QPushButton::clicked, rowWidget, [rowWidget]() {
        rowWidget->deleteLater();
    });

    rowLayout->addWidget(DelRowButton);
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
    extraListText->setFixedSize(250,30);
    extraListLayout -> addWidget(extraListText);

    auto *extraRatingText = new QLineEdit();
    extraRatingText->setPlaceholderText("Баллы");
    extraRatingText->setFixedSize(115, 30);

    auto *DelRowButton = new QPushButton("×");
    DelRowButton->setFixedSize(22,22);
    DelRowButton->setCursor(Qt::PointingHandCursor);
    DelRowButton->setStyleSheet(
        "QPushButton { background-color: #E5484D; color: black; border: none; border-radius: 4px; font-weight: bold; }"
        "QPushButton:hover { background-color: #C93B40; }"
    );

    connect(DelRowButton, &QPushButton::clicked, rowWidget, [rowWidget]() {
        rowWidget->deleteLater();
    });

    rowLayout->addWidget(DelRowButton);
    rowLayout->addWidget(extraListText);
    rowLayout->addWidget(extraRatingText);

    rowLayout->setSpacing(12);
    rowLayout->addStretch();

    extraListLayout->addWidget(rowWidget);
}
