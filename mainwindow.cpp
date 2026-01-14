#include "mainwindow.h"
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QDate>
#include <QRegularExpressionValidator>
#include <QRegularExpression>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_selectedStudentId(-1)
{
    setWindowTitle("Управление студентами");
    setGeometry(100, 100, 900, 600);

    setupUI();
    connectDatabase();
    loadStudentsList();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

    // Список студентов (лево)
    QVBoxLayout *leftLayout = new QVBoxLayout();
    leftLayout->addWidget(new QLabel("Список студентов:"));
    studentListWidget = new QListWidget();
    leftLayout->addWidget(studentListWidget);

    // Форма (право)
    QVBoxLayout *rightLayout = new QVBoxLayout();
    QGroupBox *infoGroup = new QGroupBox("Информация о студенте");
    QVBoxLayout *infoLayout = new QVBoxLayout(infoGroup);

    // ФИО
    infoLayout->addWidget(new QLabel("ФИО: *"));
    fioEdit = new QLineEdit();
    fioEdit->setPlaceholderText("Иванов Иван Иванович");
    infoLayout->addWidget(fioEdit);

    // Email
    infoLayout->addWidget(new QLabel("Email:"));
    emailEdit = new QLineEdit();
    emailEdit->setPlaceholderText("ivanov@gmail.com");
    QRegularExpression emailRegex(R"([a-zA-Z0-9._%+-]+@(gmail|yandex|mail)\.(com|ru))");
    emailEdit->setValidator(new QRegularExpressionValidator(emailRegex, this));
    infoLayout->addWidget(emailEdit);

    // Телефон
    infoLayout->addWidget(new QLabel("Телефон:"));
    phoneEdit = new QLineEdit();
    phoneEdit->setPlaceholderText("+79001234567");
    QRegularExpression phoneRegex(R"([+]?[0-9]{11})");
    phoneEdit->setValidator(new QRegularExpressionValidator(phoneRegex, this));
    infoLayout->addWidget(phoneEdit);

    // Дата
    infoLayout->addWidget(new QLabel("Дата поступления:"));
    enrollmentDateEdit = new QDateEdit(QDate::currentDate());
    infoLayout->addWidget(enrollmentDateEdit);

    rightLayout->addWidget(infoGroup);

    // Кнопки
    QHBoxLayout *buttonsLayout = new QHBoxLayout();
    addBtn = new QPushButton("Добавить");
    updateBtn = new QPushButton("Сохранить");
    deleteBtn = new QPushButton("Удалить");
    clearBtn = new QPushButton("Очистить");

    buttonsLayout->addWidget(addBtn);
    buttonsLayout->addWidget(updateBtn);
    buttonsLayout->addWidget(deleteBtn);
    buttonsLayout->addWidget(clearBtn);
    rightLayout->addLayout(buttonsLayout);

    statusLabel = new QLabel("Готов к работе");
    rightLayout->addWidget(statusLabel);
    rightLayout->addStretch();

    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addLayout(rightLayout, 1);

    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAddStudent);
    connect(updateBtn, &QPushButton::clicked, this, &MainWindow::onUpdateStudent);
    connect(deleteBtn, &QPushButton::clicked, this, &MainWindow::onDeleteStudent);
    connect(clearBtn, &QPushButton::clicked, this, &MainWindow::onClearForm);
    connect(studentListWidget, &QListWidget::itemClicked, this, &MainWindow::onSelectStudent);
}

void MainWindow::connectDatabase()
{
    if (!m_database.connect("students.db")) {
        statusLabel->setText("[ОШИБКА] Ошибка подключения БД!");
        QMessageBox::critical(this, "База данных", "Ошибка создания students.db!");
    } else {
        statusLabel->setText("[ОК] БД подключена");
        refreshStudentsList();
    }
}

void MainWindow::refreshStudentsList()
{
    studentListWidget->clear();
    auto students = m_database.getAllStudents();

    for (const Student &student : students) {
        QString text = QString("%1\nEmail: %2 | Phone: %3")
        .arg(student.getFio())
            .arg(student.getEmail())
            .arg(student.getPhone());

        QListWidgetItem *item = new QListWidgetItem(text);
        item->setData(Qt::UserRole, student.getId());
        studentListWidget->addItem(item);
    }
}

void MainWindow::onSelectStudent(QListWidgetItem *item)
{
    if (!item) return;

    m_selectedStudentId = item->data(Qt::UserRole).toInt();
    Student student = m_database.getStudentById(m_selectedStudentId);

    fioEdit->setText(student.getFio());
    emailEdit->setText(student.getEmail());
    phoneEdit->setText(student.getPhone());
    enrollmentDateEdit->setDate(student.getEnrollmentDate());

    statusLabel->setText(QString("Редактирование ID: %1").arg(m_selectedStudentId));
}

void MainWindow::onAddStudent()
{
    QString fio = fioEdit->text().trimmed();
    if (fio.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "ФИО обязательно!");
        fioEdit->setFocus();
        return;
    }

    // Телефон проверка
    QString phoneText = phoneEdit->text();
    QString cleanPhone = phoneText.replace(QRegularExpression("[^0-9]"), "");
    if (cleanPhone.length() != 11) {
        QMessageBox::warning(this, "Ошибка телефона",
                             QString("Нужно 11 цифр!\nБыло: %1 (%2 цифр)").arg(phoneText).arg(cleanPhone.length()));
        phoneEdit->selectAll();
        phoneEdit->setFocus();
        return;
    }

    QString email = emailEdit->text().trimmed().toLower();
    if (!email.isEmpty()) {
        if (!email.endsWith("@gmail.com") &&
            !email.endsWith("@yandex.ru") &&
            !email.endsWith("@mail.ru")) {
            QMessageBox::warning(this, "Email",
                                 "Разрешены только:\n- Gmail (@gmail.com)\n- Yandex (@yandex.ru)\n- Mail.ru (@mail.ru)");
            emailEdit->setFocus();
            return;
        }
    }

    Student student(-1, fio, email, phoneText, enrollmentDateEdit->date());

    if (m_database.addStudent(student)) {
        statusLabel->setText("[ОК] Новый студент добавлен!");
        onClearForm();
        refreshStudentsList();
    } else {
        statusLabel->setText("[ОШИБКА] Ошибка добавления");
        QMessageBox::critical(this, "Ошибка", "Не удалось сохранить в БД!");
    }
}

void MainWindow::onUpdateStudent()
{
    if (m_selectedStudentId <= 0) {
        QMessageBox::warning(this, "Ошибка", "Сначала выбери студента из списка!");
        return;
    }

    // Те же проверки что в onAddStudent
    QString fio = fioEdit->text().trimmed();
    if (fio.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "ФИО обязательно!");
        return;
    }

    QString cleanPhone = phoneEdit->text().replace(QRegularExpression("[^0-9]"), "");
    if (cleanPhone.length() != 11) {
        QMessageBox::warning(this, "Телефон", "11 цифр обязательно!");
        return;
    }

    Student student(m_selectedStudentId, fio, emailEdit->text().trimmed(),
                    phoneEdit->text(), enrollmentDateEdit->date());

    if (m_database.updateStudent(student)) {
        statusLabel->setText("[ОК] Студент обновлён!");
        refreshStudentsList();
    } else {
        statusLabel->setText("[ОШИБКА] Ошибка обновления");
    }
}

void MainWindow::onDeleteStudent()
{
    if (m_selectedStudentId <= 0) {
        QMessageBox::warning(this, "Ошибка", "Выбери студента!");
        return;
    }

    QString studentName = fioEdit->text();
    if (QMessageBox::question(this, "Подтверждение",
                              QString("Удалить студента?\n\n%1").arg(studentName)) == QMessageBox::Yes) {

        if (m_database.deleteStudent(m_selectedStudentId)) {
            statusLabel->setText("[ОК] Студент удалён");
            onClearForm();
            refreshStudentsList();
        } else {
            statusLabel->setText("[ОШИБКА] Ошибка удаления");
        }
    }
}

void MainWindow::onClearForm()
{
    fioEdit->clear();
    emailEdit->clear();
    phoneEdit->clear();
    enrollmentDateEdit->setDate(QDate::currentDate());
    m_selectedStudentId = -1;
    studentListWidget->clearSelection();
    statusLabel->setText("Форма очищена");
    fioEdit->setFocus();
}

void MainWindow::loadStudentsList()
{
    refreshStudentsList();
}
