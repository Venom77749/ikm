#ifndef STUDENT_H
#define STUDENT_H

#include <QString>
#include <QDate>

class Student
{
public:
    Student() : m_id(-1), m_fio(""), m_email(""), m_phone(""), m_enrollmentDate(QDate::currentDate()) {}

    Student(int id, const QString &fio, const QString &email, const QString &phone, const QDate &enrollmentDate);

    int getId() const { return m_id; }
    QString getFio() const { return m_fio; }
    QString getEmail() const { return m_email; }
    QString getPhone() const { return m_phone; }
    QDate getEnrollmentDate() const { return m_enrollmentDate; }

    void setId(int id) { m_id = id; }
    void setFio(const QString &fio) { m_fio = fio; }
    void setEmail(const QString &email) { m_email = email; }
    void setPhone(const QString &phone) { m_phone = phone; }
    void setEnrollmentDate(const QDate &date) { m_enrollmentDate = date; }

    bool isValid() const;

private:
    int m_id;
    QString m_fio;
    QString m_email;
    QString m_phone;
    QDate m_enrollmentDate;
};

#endif // STUDENT_H
