//
// Created by tomat on 12/8/2026.
//

#ifndef RAITING_KPI_MAINWINDOW_H
#define RAITING_KPI_MAINWINDOW_H
#include <qcoreapplication.h>
#include <QVBoxLayout>
#include <QWidget>


class MainWindow: public QWidget {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    void addSubjectRow();
    void delSubjectRow();
    void addExtraRow();
    void delExtraRow();
    QVBoxLayout *subjectsListLayout; // ? предмет
    QVBoxLayout *extraListLayout; // ! название доп баллов
    QVBoxLayout *RatingListLayout; // ? рейтинг по предмету
    QVBoxLayout *extraRatingLayout; // ! доп балы
};


#endif //RAITING_KPI_MAINWINDOW_H
