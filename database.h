#ifndef DATABASE_H
#define DATABASE_H

#include <QString>
#include <QList>
#include <QSqlDatabase>
#include "student.h"

class Database
{
public:
    Database();
    ~Database();

    bool connect(const QString &filename = "students.db");

    void disconnect();
    bool isConnected() const;

    // CRUD операции
    QList<Student> getAllStudents();
    Student getStudentById(int id);
    bool addStudent(const Student &student);
    bool updateStudent(const Student &student);
    bool deleteStudent(int id);

private:
    QSqlDatabase m_db;
    bool m_isConnected;
    int m_id = -1;
    QString m_fio = "";
    QString m_name = "";
    QString m_patronymic = "";
    QString m_email = "";
    QString m_phone = "";
    QDate m_enrollmentDate = QDate::currentDate();
};

#endif // DATABASE_H
