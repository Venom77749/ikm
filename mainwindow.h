#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QLineEdit>
#include <QDateEdit>
#include <QPushButton>
#include <QLabel>
#include <QRegularExpressionValidator>
#include "database.h"
#include "student.h"

QT_BEGIN_NAMESPACE
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddStudent();
    void onUpdateStudent();
    void onDeleteStudent();
    void onSelectStudent(QListWidgetItem *item);
    void onClearForm();
    void loadStudentsList();

private:
    void setupUI();
    void connectDatabase();
    void refreshStudentsList();

    QListWidget *studentListWidget;
    QLineEdit *fioEdit;
    QLineEdit *emailEdit;
    QLineEdit *phoneEdit;
    QDateEdit *enrollmentDateEdit;
    QPushButton *addBtn;
    QPushButton *updateBtn;
    QPushButton *deleteBtn;
    QPushButton *clearBtn;
    QLabel *statusLabel;

    Database m_database;
    int m_selectedStudentId;
};

#endif // MAINWINDOW_H
