#include "student.h"

Student::Student(int id, const QString &fio, const QString &email,
                 const QString &phone, const QDate &date)
    : m_id(id), m_fio(fio), m_email(email), m_phone(phone), m_enrollmentDate(date)
{
}

bool Student::isValid() const
{
    return !m_fio.isEmpty();
}
