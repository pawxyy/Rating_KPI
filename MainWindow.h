#ifndef RAITING_KPI_MAINWINDOW_H
#define RAITING_KPI_MAINWINDOW_H
#include <qcoreapplication.h>
#include <QVBoxLayout>
#include <QWidget>
#include <QLabel>
#include <QPushButton>


class MainWindow: public QWidget {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    void addSubjectRow();
    void addExtraRow();
    void calculateRating();
    void openTokenWindow();
    void tokenRequest(const QString &token, QDialog *popup, QPushButton *button, QLabel *statusLabel);
    void addSubjectRowData(const QString &name, const QString &score);
    QVBoxLayout *subjectsListLayout; // ? предмет
    QVBoxLayout *extraListLayout; // ! название доп баллов
    QLabel *Results;

};


#endif //RAITING_KPI_MAINWINDOW_H
