#include <QApplication>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QTimeEdit>
#include <QDateEdit>
#include <QDialog>
#include <QCheckBox>
#include <QHBoxLayout>
#include <QTimer>
#include <QDateTime>
#include <QSoundEffect>
#include <QMessageBox>

int alarmCount = 0;
QVector<QTime> alarmTimes;
QVector<QDate> alarmDates;
QVector<bool> alarmEnabled;
QSoundEffect* alarmSound;

QTimer* checkTimer;

QMainWindow* mainWindow;
QVBoxLayout* mainLayout;
QPushButton* addButton; // Store reference to add button

void addAlarmButtonClicked();
void showAddAlarmDialog();
void addNewAlarm(const QTime& time, const QDate& date);
void updateAlarmDisplay();
void toggleAlarm(int index, bool enabled);
void checkAlarms();

int main(int argc, char* argv[]) {

    QApplication app(argc, argv);
    mainWindow = new QMainWindow;
    mainWindow->setWindowTitle("qtAlarm: Alarm App");
    mainWindow->resize(400,300);

    QWidget* centralWidget = new QWidget;
    mainWindow->setCentralWidget(centralWidget);

    mainLayout = new QVBoxLayout(centralWidget);

    addButton = new QPushButton("Add Alarm");
    mainLayout->addWidget(addButton);

    QObject::connect(addButton, &QPushButton::clicked, addAlarmButtonClicked);

    checkTimer = new QTimer;
    checkTimer->start(1000);
    QObject::connect(checkTimer, &QTimer::timeout, checkAlarms);

    alarmSound = new QSoundEffect;
    alarmSound->setSource(QUrl::fromLocalFile("audio/alarm.wav"));

    mainWindow->show();

    return app.exec();

}

void addAlarmButtonClicked() {
    if (alarmCount < 5) {
        showAddAlarmDialog();
    }
}

void showAddAlarmDialog() {
    QDialog dialog(mainWindow);
    dialog.setWindowTitle("Add New Alarm");

    QVBoxLayout* layout = new QVBoxLayout(&dialog);

    QTimeEdit* timeEdit = new QTimeEdit;
    timeEdit->setDisplayFormat("HH:mm");
    layout->addWidget(new QLabel("Alarm Time"));
    layout->addWidget(timeEdit);

    QDateEdit* dateEdit = new QDateEdit;
    dateEdit->setDisplayFormat("dd.MM.yyyy");
    dateEdit->setDate(QDate::currentDate());
    layout->addWidget(new QLabel("Alarm Date"));
    layout->addWidget(dateEdit);

    QPushButton* okButton = new QPushButton("OK");
    layout->addWidget(okButton);
    QObject::connect(okButton, &QPushButton::clicked, [&]() {
        addNewAlarm(timeEdit->time(), dateEdit->date());
        dialog.close();
    });

    dialog.exec();
}

void addNewAlarm(const QTime& time, const QDate& date) {
    alarmTimes.append(time);
    alarmDates.append(date);
    alarmEnabled.append(true);
    alarmCount++;
    updateAlarmDisplay();
}

void updateAlarmDisplay() {
    // Remove the add button temporarily
    mainLayout->removeWidget(addButton);

    // Clear all existing alarm items
    QLayoutItem* item;
    while ((item = mainLayout->takeAt(0)) != nullptr) {
        if (item->layout()) {
            // Handle nested layouts
            QLayout* nestedLayout = item->layout();
            QLayoutItem* nestedItem;
            while ((nestedItem = nestedLayout->takeAt(0)) != nullptr) {
                delete nestedItem->widget();
                delete nestedItem;
            }
            delete nestedLayout;
        } else if (item->widget()) {
            delete item->widget();
        }
        delete item;
    }

    // Add all alarms
    for (int i = 0; i < alarmCount; i++) {
        QWidget* alarmWidget = new QWidget;
        QHBoxLayout* alarmLayout = new QHBoxLayout(alarmWidget);

        QLabel* alarmLabel = new QLabel(
            QString("Alarm %1: %2 on %3")
                .arg(i+1)
                .arg(alarmTimes[i].toString("HH:mm"))
                .arg(alarmDates[i].toString("dd.MM.yyyy"))
            );
        alarmLayout->addWidget(alarmLabel);

        QCheckBox* toggle = new QCheckBox("Enabled");
        toggle->setChecked(alarmEnabled[i]);
        alarmLayout->addWidget(toggle);

        QObject::connect(toggle, &QCheckBox::toggled, [i](bool checked) {
            toggleAlarm(i, checked);
        });

        mainLayout->addWidget(alarmWidget);
    }

    // Add the button back at the end
    mainLayout->addWidget(addButton);
}

void toggleAlarm(int index, bool enabled) {
    if (index >= 0 && index < alarmCount) {
        alarmEnabled[index] = enabled;
    }
}

void checkAlarms() {
    QDateTime now = QDateTime::currentDateTime();
    for (int i = 0; i < alarmCount; i++) {
        if (alarmEnabled[i]) {
            QDateTime alarmDateTime(alarmDates[i], alarmTimes[i]);
            if (now >= alarmDateTime && now < alarmDateTime.addSecs(60)) {
                alarmSound->play();
                QMessageBox::information(mainWindow, "Alarm!", QString("Alarm %1 is ringing").arg(i+1));

                alarmEnabled[i] = false;
                updateAlarmDisplay();
            }
        }
    }
}
