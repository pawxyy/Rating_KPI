#include "MainWindow.h"

#include <QApplication>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QScrollArea>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QDialog>
#include <QNetworkReply>
#include <QJsonObject>
#include <QJsonArray>
#include <QPointer>
#include <QComboBox>


MainWindow::MainWindow(QWidget *parent) {
    QVBoxLayout *column = new QVBoxLayout();
    QHBoxLayout *columnsLayouts = new QHBoxLayout();
    QHBoxLayout *headerLayout = new QHBoxLayout();

    QLabel *title = new QLabel("Дисципліни");
    title->setFixedHeight(40);

    QLabel *title_sub = new QLabel("Додаткові бали");
    title_sub->setFixedHeight(40);

    Results = new QLabel("Результат:");
    QFont font_results = Results->font();
    font_results.setBold(true);
    font_results.setPointSize(20);
    Results->setFont(font_results);

    QFont font = title->font();
    font.setBold(true);
    font.setPointSize(20);

    title->setFont(font);
    title_sub->setFont(font);
    QHBoxLayout *row = new QHBoxLayout();
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QPushButton *add = new QPushButton("+");

    QHBoxLayout *bottomRow = new QHBoxLayout();
    QPushButton *calcBut = new QPushButton("Розрахувати");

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

    QPushButton *tokenButton = new QPushButton("Взяти з сайту");
    tokenButton->setFixedSize(200,60);
    tokenButton->setStyleSheet(
        "QPushButton{background-color: #14B8A6; color: black; border: none; border-radius: 12px; font-size: 18px; font-weight: bold;}"
    "QPushButton:hover{background-color: #0D9488;}"
    "QPushButton:pressed{background-color: #0F766E;}");
    tokenButton->setCursor(Qt::PointingHandCursor);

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


    QScrollArea *subjectsScroll = new QScrollArea();
    subjectsScroll->setWidgetResizable(true);

    QWidget *subjectsContainer = new QWidget();
    subjectsListLayout = new QVBoxLayout(subjectsContainer);
    subjectsListLayout->setAlignment(Qt::AlignTop);
    subjectsScroll->setWidget(subjectsContainer);
    subjectsScroll->setMaximumHeight(400);
    columnsLayouts->addWidget(subjectsScroll, 1);

    QScrollArea *extraScroll = new QScrollArea();
    extraScroll->setWidgetResizable(true);
    QWidget *extraContainer = new QWidget();
    extraListLayout = new QVBoxLayout(extraContainer);
    extraListLayout->setAlignment(Qt::AlignTop);
    extraScroll->setWidget(extraContainer);
    extraScroll->setMaximumHeight(350);
    columnsLayouts->addWidget(extraScroll, 1);

    semestersComboBox = new QComboBox();
    semestersComboBox->setFixedSize(200,60);
    semestersComboBox->setEditable(true);
    semestersComboBox->lineEdit()->setReadOnly(true);
    semestersComboBox->lineEdit()->setAlignment(Qt::AlignCenter);
    semestersComboBox->setStyleSheet(
    "QComboBox {"
    "    background-color: #FFFFFF;"
    "    color: black;"
    "    border: 2px solid #D4D4D8;"
    "    border-radius: 12px;"
    "    font-size: 16px;"
    "    font-weight: bold;"
    "    padding-left: 24px;"
    "    padding-right: 12px;"
    "}"
    "QComboBox:hover {"
    "    border-color: #14B8A6;"
    "}"
    "QComboBox QLineEdit {"
    "    border: none;"
    "    background: transparent;"
    "}"
    "QComboBox::drop-down {"
    "    subcontrol-origin: padding;"
    "    subcontrol-position: top right;"
    "    width: 32px;"
    "    border: none;"
    "    background: transparent;"
    "}"
    "QComboBox::down-arrow {"
    "    width: 0;"
    "    height: 0;"
    "    border-left: 5px solid transparent;"
    "    border-right: 5px solid transparent;"
    "    border-top: 6px solid #18181B;"
    "    margin-right: 8px;"
    "}"
    "QComboBox QAbstractItemView {"
    "    background-color: #FFFFFF;"
    "    border: 2px solid #D4D4D8;"
    "    border-radius: 8px;"
    "    outline: 0;"
    "    selection-background-color: #14B8A6;"
    "    selection-color: black;"
    "    font-size: 15px;"
    "    font-weight: bold;"
    "    padding: 4px;"
    "}"
);

    headerLayout->addWidget(title);
    headerLayout->addWidget(title_sub);

    bottomRow->addStretch();
    bottomRow->addWidget(semestersComboBox);
    bottomRow->addSpacing(12);
    bottomRow->addWidget(calcBut);
    bottomRow->addSpacing(12);
    bottomRow->addWidget(tokenButton);
    bottomRow->addStretch();

    row->addWidget(add);
    row->addWidget(add_sub);

    column->addLayout(headerLayout);
    column->addLayout(row);
    column->addLayout(columnsLayouts,1);
    column->addWidget(Results, 0, Qt::AlignCenter);
    column->addSpacing(20);
    column->addLayout(bottomRow);

    connect(add, &QPushButton::clicked, this, &MainWindow::addSubjectRow);
    connect(add_sub, &QPushButton::clicked, this, &MainWindow::addExtraRow);
    connect(calcBut, &QPushButton::clicked, this, &MainWindow::calculateRating);
    connect(tokenButton, &QPushButton::clicked, this, &MainWindow::openTokenWindow);
    connect(semestersComboBox, &QComboBox::currentIndexChanged, this, [this]{
        QString semID = semestersComboBox->currentData().toString();
        if (!savedToken.isEmpty())
            tokenRequest(savedToken, semID, nullptr, nullptr);
    });
    mainLayout->addLayout(column);
}


void MainWindow::addSubjectRow() {
    addSubjectRowData("", "");
}
void MainWindow::addExtraRow() {
    auto *rowWidget = new QWidget();
    auto *rowLayout = new QHBoxLayout(rowWidget);

    rowLayout->setContentsMargins(0,0,0,0);

    auto *extraListText = new QLineEdit();
    extraListText->setPlaceholderText("Активність");
    extraListText->setFixedSize(230,30);

    auto *Rating = new QLineEdit(this);
    Rating->setObjectName("score");
    QRegularExpression rx(R"(^(100([.,]0{1,2})?|\d{1,2}([.,]\d{1,2})?)$)");
    Rating->setPlaceholderText("Бал (0-100)");
    Rating->setValidator(new QRegularExpressionValidator(rx, Rating));
    Rating->setFixedSize(75, 30);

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
    rowLayout->addWidget(Rating);

    rowLayout->setSpacing(12);
    rowLayout->addStretch();

    extraListLayout->addWidget(rowWidget);
}

void MainWindow::calculateRating() {
    double sumSubjects = 0.0;
    int countSubjets = 0;

    for (int i = 0; i < subjectsListLayout->count(); i++) {
        QWidget *rowWidget = subjectsListLayout->itemAt(i)->widget();
        if (!rowWidget)
            continue;
        QLineEdit *edit = rowWidget->findChild<QLineEdit*>("score");
        if (!edit)
            continue;
        QString text = edit->text().trimmed();
        text.replace(",",".");

        bool is_ok = false;
        double value = text.toDouble(&is_ok);

        if(is_ok) {
            sumSubjects += value;
            countSubjets++;
        }
    }

    double sumExtra = 0.0;

    for (int i = 0; i < extraListLayout->count(); i++) {
        QWidget *rowWidget = extraListLayout->itemAt(i)->widget();
        if (!rowWidget)
            continue;
        QLineEdit *edit = rowWidget->findChild<QLineEdit*>("score");
        if (!edit)
            continue;
        QString text = edit->text().trimmed();
        text.replace(",",".");

        bool is_ok = false;
        double value = text.toDouble(&is_ok);

        if(is_ok) {
            sumExtra += value;
        }
    }

    if (sumExtra > 100.00)
        sumExtra = 100.00;
    if (countSubjets == 0) {
        Results->setText("Результат: введіть бали😡");
        return;
    }

    double result = 0.95 * (sumSubjects/countSubjets) + 0.05 * sumExtra;
    Results->setText("Результат: " + QString::number(result, 'f', 2));
}

void MainWindow::openTokenWindow() {

    if (tokenPopup && tokenPopup->isVisible()) {
        tokenPopup->raise();
        tokenPopup->activateWindow();
        return;
    }

    tokenPopup = new QDialog(this);
    tokenPopup->setWindowTitle("Token");
    tokenPopup->setFixedSize(600,185);
    tokenPopup->setAttribute(Qt::WA_DeleteOnClose);

    auto layout = new QVBoxLayout(tokenPopup);
    layout->setContentsMargins(20, 25, 20, 20);
    layout->setSpacing(15);

    auto *token = new QLineEdit();
    token->setPlaceholderText("Вставте сюди токен з сайту");
    token->setFixedSize(500,40);
    token->setEchoMode(QLineEdit::Password);

    auto *button = new QPushButton("Завантажити");
    button->setFixedSize(160,40);
    button->setStyleSheet(
        "QPushButton{background-color: #14B8A6; color: black; border: none; border-radius: 12px; font-size: 18px; font-weight: bold;}"
    "QPushButton:hover{background-color: #0D9488;}"
    "QPushButton:pressed{background-color: #0F766E;}");
    button->setCursor(Qt::PointingHandCursor);

    auto *statusLabel = new QLabel("");
    statusLabel->setStyleSheet("color: #E5484D;");


    layout->addWidget(statusLabel, 0, Qt::AlignHCenter);
    layout->addWidget(token, 0, Qt::AlignHCenter);
    layout->addStretch();
    layout->addWidget(button, 0, Qt::AlignHCenter);

    connect(button, &QPushButton::clicked, tokenPopup, [this, token, button, statusLabel]() {
        QString text = token->text().trimmed();
        if (text.isEmpty()) {
            statusLabel->setText("Введіть токен");
            return;
        }
        button->setEnabled(false);
        statusLabel->setText("Перевірка...");
        tokenRequest(text, "", button, statusLabel);
    });
    tokenPopup->show();
}

void MainWindow::tokenRequest(const QString &token, QString semesterID, QPushButton *button, QLabel *statusLabel){

    QString cleanToken = token.trimmed();
    cleanToken.remove(QRegularExpression(R"([^\x21-\x7E])"));
    QString url = "https://ecampus.kpi.ua/en/module/vedomoststud?_rsc";
    if (!semesterID.isEmpty()) {
        url += "&semesterId=" + semesterID;
    }
    QNetworkRequest request{QUrl(url)};
    auto *manager = new QNetworkAccessManager(this);
    request.setRawHeader("RSC", "1");
    request.setRawHeader("Cookie", cleanToken.toLatin1());
    request.setRawHeader("User-Agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64; rv:134.0) Gecko/20100101 Firefox/134.0");

    QNetworkReply *reply = manager->get(request);

    QPointer<QLabel> safeStatus = statusLabel;
    QPointer<QPushButton> safeButton = button;

    bool isFromPopup = (button != nullptr);

    connect(reply, &QNetworkReply::finished, this, [this, reply, manager, cleanToken, safeStatus, safeButton, isFromPopup]() {
        qDebug() << reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

        if (reply->error() != QNetworkReply::NoError) {
            qDebug() << reply->errorString();
        }

        QByteArray BArray = reply->readAll();
        QList<QByteArray> lines = BArray.split('\n');
        qDebug() << "Token len:" << cleanToken.length() << "Size:" << BArray.size() << "Has termResults:" << BArray.contains("\"termResults\"");
        qDebug() << "Final URL:" << reply->url() << "Has login:" << BArray.contains("login");
        if (reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt() == 200 && BArray.contains("\"termResults\"")) {
            savedToken = cleanToken;
            if (tokenPopup)
                tokenPopup->close();
        }
        else {
            if (safeStatus)
                safeStatus->setText("Недійсний токен. Повторіть спробу");
            if (safeButton)
                safeButton->setEnabled(true);
        }
        for (const QByteArray & line : lines) {
            if (line.contains("\"termResults\""))
            {
                int startIndex = line.indexOf('{');
                int endIndex = line.lastIndexOf('}');

                if (startIndex != -1 && endIndex != -1 && endIndex > startIndex) {
                    QByteArray clearJson = line.mid(startIndex, endIndex - startIndex + 1);
                    QJsonDocument document = QJsonDocument::fromJson(clearJson);
                    if (document.isObject()) {
                        QJsonObject object = document.object();
                        QJsonObject termResults = object["termResults"].toObject();
                        QJsonArray semesters = object["semesters"].toArray();
                        QJsonArray disciplines = termResults["disciplines"].toArray();

                        while (auto *item = subjectsListLayout->takeAt(0)) {
                            delete item->widget();
                            delete item;
                        }

                        for (const QJsonValue &val : disciplines) {
                            QJsonObject item = val.toObject();
                            QString name = item["name"].toString();

                            if (item["mark"].isNull()) {
                                addSubjectRowData(name, "");
                            }
                            else {
                                addSubjectRowData(name, QString::number(item["mark"].toDouble()));
                            }
                        }
                        if (isFromPopup){
                            semestersComboBox->blockSignals(true);
                            semestersComboBox->clear();

                            semestersComboBox->addItem("Усі семестри", "");

                            for (const QJsonValue &val : semesters) {
                                int sem = val.toInt();
                                semestersComboBox->addItem("Семестр " + QString::number(sem), sem);
                            }
                            semestersComboBox->blockSignals(false);
                        }

                    }
                }
                break;
            }
        }
        reply->deleteLater();
        manager->deleteLater();
    });
}

void MainWindow::addSubjectRowData(const QString &name, const QString &score) {
    auto *rowWidget = new QWidget();
    auto *rowLayout = new QHBoxLayout(rowWidget);
    rowLayout->setContentsMargins(0,0,0,0);

    auto *subjectsListText = new QLineEdit();
    subjectsListText->setPlaceholderText("Назва дисципліни");

    subjectsListText->setText(name);
    subjectsListText->setCursorPosition(0);

    subjectsListText->setFixedSize(230,30);

    auto *Rating = new QLineEdit(this);
    Rating->setObjectName("score");
    Rating->setText(score);
    QRegularExpression rx(R"(^(100([.,]0{1,2})?|\d{1,2}([.,]\d{1,2})?)$)");
    Rating->setPlaceholderText("Бал (0-100)");
    Rating->setValidator(new QRegularExpressionValidator(rx, Rating));
    Rating->setFixedSize(75, 30);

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
    rowLayout->addWidget(Rating);
    rowLayout->setSpacing(12);
    rowLayout->addStretch();

    subjectsListLayout->addWidget(rowWidget);
}