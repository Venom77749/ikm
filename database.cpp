#include "database.h"
#include <QSqlQuery>
#include <QDebug>
#include <QSqlError>
#include <QFile>

Database::Database() : m_isConnected(false)
{
    m_db = QSqlDatabase::addDatabase("QSQLITE");
}

Database::~Database()
{
    disconnect();
}

bool Database::connect(const QString &filename)
{
    m_db.setDatabaseName(filename);

    if (!m_db.open()) {
        qDebug() << "SQLite ошибка:" << m_db.lastError().text();
        m_isConnected = false;
        return false;
    }

    QSqlQuery query(m_db);
    if (!query.exec("CREATE TABLE IF NOT EXISTS students ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                    "fio TEXT NOT NULL,"
                    "email TEXT,"
                    "phone TEXT,"
                    "enrollment_date TEXT"
                    ")")) {
        qDebug() << "Ошибка создания таблицы:" << query.lastError().text();
        return false;
    }

    m_isConnected = true;
    qDebug() << "SQLite подключён! Файл:" << filename;
    return true;
}

void Database::disconnect()
{
    if (m_isConnected && m_db.isOpen()) {
        m_db.close();
        m_isConnected = false;
    }
}

bool Database::isConnected() const
{
    return m_isConnected && m_db.isOpen();
}

QList<Student> Database::getAllStudents()
{
    QList<Student> students;
    if (!isConnected()) {
        qDebug() << "БД не подключена при getAllStudents()";
        return students;
    }

    QSqlQuery query(m_db);
    if (!query.exec("SELECT id, fio, email, phone, enrollment_date FROM students")) {
        qDebug() << "Ошибка SELECT:" << query.lastError().text();
        return students;
    }

    while (query.next()) {
        Student student(
            query.value(0).toInt(),
            query.value(1).toString(),
            query.value(2).toString(),
            query.value(3).toString(),
            QDate::fromString(query.value(4).toString(), "yyyy-MM-dd")
            );
        students.append(student);
    }
    qDebug() << "Загружено студентов:" << students.size();
    return students;
}

Student Database::getStudentById(int id)
{
    if (!isConnected()) return Student();

    QSqlQuery query(m_db);
    query.prepare("SELECT id, fio, email, phone, enrollment_date FROM students WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "Ошибка SELECT по ID:" << query.lastError().text();
        return Student();
    }

    if (!query.next()) {
        qDebug() << "Студент не найден ID:" << id;
        return Student();
    }

    return Student(
        query.value(0).toInt(),
        query.value(1).toString(),
        query.value(2).toString(),
        query.value(3).toString(),
        QDate::fromString(query.value(4).toString(), "yyyy-MM-dd")
        );
}

bool Database::addStudent(const Student &student)
{
    if (!isConnected()) {
        qDebug() << "БД не подключена при addStudent()";
        return false;
    }

    if (!student.isValid()) {
        qDebug() << "Студент не валиден (пустое ФИО)";
        return false;
    }

    QSqlQuery query(m_db);
    query.prepare("INSERT INTO students (fio, email, phone, enrollment_date) "
                  "VALUES (:fio, :email, :phone, :date)");
    query.bindValue(":fio", student.getFio());
    query.bindValue(":email", student.getEmail());
    query.bindValue(":phone", student.getPhone());

    QString dateStr = student.getEnrollmentDate().toString("yyyy-MM-dd");
    query.bindValue(":date", dateStr);

    qDebug() << "Параметры INSERT:"
             << "ФИО=" << student.getFio()
             << "Email=" << student.getEmail()
             << "Phone=" << student.getPhone()
             << "Date=" << dateStr;

    if (!query.exec()) {
        qDebug() << "Ошибка INSERT:" << query.lastError().text();
        return false;
    }

    int newId = query.lastInsertId().toInt();
    qDebug() << "Студент успешно добавлен! Новый ID:" << newId;
    return true;
}

bool Database::updateStudent(const Student &student)
{
    if (!isConnected() || student.getId() <= 0) {
        qDebug() << "БД не подключена или неверный ID при updateStudent()";
        return false;
    }

    QSqlQuery query(m_db);
    query.prepare("UPDATE students SET fio = :fio, email = :email, phone = :phone, "
                  "enrollment_date = :date WHERE id = :id");
    query.bindValue(":id", student.getId());
    query.bindValue(":fio", student.getFio());
    query.bindValue(":email", student.getEmail());
    query.bindValue(":phone", student.getPhone());
    query.bindValue(":date", student.getEnrollmentDate().toString("yyyy-MM-dd"));

    if (!query.exec()) {
        qDebug() << "Ошибка UPDATE:" << query.lastError().text();
        return false;
    }

    qDebug() << "Студент ID" << student.getId() << "обновлён";
    return true;
}

bool Database::deleteStudent(int id)
{
    if (!isConnected() || id <= 0) {
        qDebug() << "БД не подключена или неверный ID при deleteStudent()";
        return false;
    }

    QSqlQuery query(m_db);
    query.prepare("DELETE FROM students WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "Ошибка DELETE:" << query.lastError().text();
        return false;
    }

    qDebug() << "Студент ID" << id << "удалён";
    return true;
}
