#ifndef RAITING_KPI_MAINWINDOW_H
#define RAITING_KPI_MAINWINDOW_H
#include <qcoreapplication.h>
#include <QVBoxLayout>
#include <QPointer>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>


class MainWindow: public QWidget {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    void addSubjectRow();
    void addExtraRow();
    void calculateRating();
    void openTokenWindow();
    void tokenRequest(const QString &token, QString semesterID, QPushButton *button, QLabel *statusLabel);
    void addSubjectRowData(const QString &name, const QString &score);
    QVBoxLayout *subjectsListLayout; // ? предмет
    QVBoxLayout *extraListLayout; // ! название доп баллов
    QLabel *Results;
    QPointer<QDialog> tokenPopup;
    QComboBox *semestersComboBox;
    QString savedToken;
};


#endif //RAITING_KPI_MAINWINDOW_H
