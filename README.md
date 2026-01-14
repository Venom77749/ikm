## ИКМ Лысков Никита ИТ-8

#### АЛГОРИТМ РАБОТЫ ПРОГРАММЫ
1. ЗАПУСК ПРИЛОЖЕНИЯ
   - MainWindow::MainWindow()
   - setupUI() — создание интерфейса
   - connectDatabase() — подключение к students.db
   - loadStudentsList() - refreshStudentsList() - getAllStudents()

2. ОТОБРАЖЕНИЕ СПИСКА СТУДЕНТОВ
   - getAllStudents() - SELECT * FROM students
   - refreshStudentsList() - заполнение QListWidget

3. ВЫБОР СТУДЕНТА
   - Клик по элементу списка - onSelectStudent()
   - Получение ID из QListWidgetItem
   - getStudentById(id) - SELECT WHERE id
   - Заполнение формы данными

4. ДОБАВЛЕНИЕ СТУДЕНТА
   - Кнопка "Добавить" - onAddStudent()
   - Валидация (ФИО, телефон 11 цифр, email)
   - Student(-1, fio, email, phone, date)
   - addStudent() - INSERT INTO students
   - onClearForm() - refreshStudentsList()

5. ОБНОВЛЕНИЕ СТУДЕНТА
   - Кнопка "Сохранить" - onUpdateStudent()
   - Проверка выбранного студента (m_selectedStudentId > 0)
   - Валидация данных
   - Student(id, fio, email, phone, date)
   - updateStudent() - UPDATE students SET ... WHERE id
   - refreshStudentsList()

6. УДАЛЕНИЕ СТУДЕНТА
   - Кнопка "Удалить" - onDeleteStudent()
   - Проверка выбранного студента
   - QMessageBox::question() - подтверждение
   - deleteStudent(id) - DELETE FROM students WHERE id
   - onClearForm() - refreshStudentsList()

7. ОЧИСТКА ФОРМЫ
   - Кнопка "Очистить" - onClearForm()
   - Очистка всех полей
   - m_selectedStudentId = -1
   - Снятие выделения в списке

8. ЗАКРЫТИЕ ПРИЛОЖЕНИЯ
   - MainWindow::~MainWindow()
   - Database::~Database() - disconnect()


8. ЗАКРЫТИЕ ПРИЛОЖЕНИЯ
   - MainWindow::~MainWindow()
   - Database::~Database() → disconnect()

<img width="1116" height="773" alt="image" src="https://github.com/user-attachments/assets/8388b0cf-a030-4bec-b8be-2ff8f5fc9091" />
