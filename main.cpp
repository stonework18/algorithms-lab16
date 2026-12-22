#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <memory>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <numeric>
#include <limits>
using namespace std;
// 1. иерархия курсов
class Course {
protected:
    string id, title, teacher, day, time, room;
public:
    Course(string id, string title, string teacher,
        string day, string time, string room)
        : id(move(id)), title(move(title)), teacher(move(teacher)),
        day(move(day)), time(move(time)), room(move(room)) {
    }
    virtual ~Course() = default; // Виртуальный деструктор обязателен
    // Геттеры базовых полей
    const string& getId() const { return id; }
    const string& getDay() const { return day; }
    const string& getTime() const { return time; }
    // Виртуальные методы
    virtual string getType() const = 0;
    virtual void conduct() const = 0;
    virtual void print() const = 0;
};
// Лекционный курс
class LectureCourse : public Course {
    int hours; bool slides;
public:
    LectureCourse(string id, string t, string teach, string d, string tm, string r, int h, bool s)
        : Course(move(id), move(t), move(teach), move(d), move(tm), move(r)),
        hours(h), slides(s) {
    }
    string getType() const override { return "Лекция"; } 
    void conduct() const override { // Метод проведения лекции
        cout << "  Лекция (" << hours << " ч., слайды: " << (slides ? "да" : "нет") << ")\n";
    }
    void print() const override { // Метод вывода 
        cout << "[" << id << "] " << getType() << ": " << title
            << " | " << teacher << " | " << day << " " << time
            << " | ауд. " << room << "\n";
        conduct();
    } // Геттеры
    int getHours() const { return hours; }
    bool getSlides() const { return slides; }
};
// Лабораторный курс
class LabCourse : public Course {
    int labs; string software;
public:
    LabCourse(string id, string t, string teach, string d, string tm, string r,
        int l, string sw)
        : Course(move(id), move(t), move(teach), move(d), move(tm), move(r)),
        labs(l), software(move(sw)) {
    }
    string getType() const override { return "Лабораторная"; }
    void conduct() const override {
        cout << "  Лабораторная (" << labs << " работ, ПО: " << software << ")\n";
    }
    void print() const override {
        cout << "[" << id << "] " << getType() << ": " << title
            << " | " << teacher << " | " << day << " " << time
            << " | ауд. " << room << "\n";
        conduct();
    }
    int getLabs() const { return labs; }
    const string& getSoftware() const { return software; }
};
// Экзаменационный курс
class ExamCourse : public Course {
    int maxPoints; bool oral;
public:
    ExamCourse(string id, string t, string teach, string d, string tm, string r,
        int mp, bool o)
        : Course(move(id), move(t), move(teach), move(d), move(tm), move(r)),
        maxPoints(mp), oral(o) {
    }
    string getType() const override { return "Экзамен"; }
    void conduct() const override {
        cout << "  Экзамен (" << (oral ? "устный" : "письменный")
            << ", макс. " << maxPoints << ")\n";
    }
    void print() const override {
        cout << "[" << id << "] " << getType() << ": " << title
            << " | " << teacher << " | " << day << " " << time
            << " | ауд. " << room << "\n";
        conduct();
    }
    int getMaxPoints() const { return maxPoints; }
    bool isOral() const { return oral; }
};

// 2. Стратегия. 
class GradingStrategy {
public:
    // Виртуальные методы
    virtual string evaluate(const vector<double>& marks) const = 0;
    virtual string getName() const = 0;
    virtual ~GradingStrategy() = default;
};

class ECTSStrategy : public GradingStrategy {
public:
    string getName() const override { return "ECTS (A-F)"; }
    string evaluate(const vector<double>& marks) const override {
        if (marks.empty()) return "Нет оценок";
        double avg = accumulate(marks.begin(), marks.end(), 0.0) / marks.size(); // Складываем все оценки и делим на общее кол-во
        ostringstream oss;
        oss << fixed << setprecision(1) << "Средний " << avg << " -> ";
        if (avg >= 90) oss << "A"; 
        else if (avg >= 80) oss << "B";
        else if (avg >= 70) oss << "C"; 
        else if (avg >= 60) oss << "D";
        else oss << "F";
        return oss.str();
    }
};

// 3. СТУДЕНТ 
struct Student {
    string id, name, group; 
    int year = 1; // Курс 
    map<string, vector<double>> grades; // Оценки по каждому курсу

    Student() = default;
    Student(string id, string name, string group, int year)
        : id(move(id)), name(move(name)), group(move(group)), year(year) {
    }
    // Метод добавления оценки
    void addGrade(const string& cid, double mark) { grades[cid].push_back(mark); }
    // Метод вывода
    void print() const {
        cout << "[" << id << "] " << name << " (" << group << ", " << year << " курс)\n";
        for (auto& [cid, marks] : grades) {
            cout << "   " << cid << ":";
            for (double m : marks) cout << " " << m;
            cout << "\n";
        }
    }
};

// 4. СИСТЕМА УПРАВЛЕНИЯ КУРСАМИ
class CourseSystem {
    vector<unique_ptr<Course>> courses;
    vector<Student> students;
    // Нахождение курса 
    Course* findCourse(const string& id) const {
        for (auto& c : courses) if (c->getId() == id) return c.get();
        return nullptr;
    } // Нахождение студента
    Student* findStudent(const string& id) {
        for (auto& s : students) if (s.id == id) return &s;
        return nullptr;
    }

public:
    // Метод добавления курса
    void addCourse(unique_ptr<Course> c) {
        if (findCourse(c->getId())) { cout << "Курс уже есть!\n"; return; }
        courses.push_back(move(c));
    } // Метод добавления студента
    void addStudent(const Student& s) {
        if (findStudent(s.id)) { cout << "Студент уже есть!\n"; return; }
        students.push_back(s);
    } // Метод добавления оценки
    void addGrade(const string& sid, const string& cid, double mark) {
        if (!findCourse(cid)) { cout << "Курс не найден!\n"; return; } // Есть такой курс?
        auto* st = findStudent(sid);
        if (!st) { cout << "Студент не найден!\n"; return; } // Есть такой студент?
        st->addGrade(cid, mark); // Добавляем оценку студенту
        cout << "Оценка " << mark << " выставлена.\n";
    }
    // Полиморфный вывод всех курсов
    void showCourses() const {
        cout << "\nКУРСЫ\n";
        for (auto& c : courses) { c->print(); cout << "---\n"; }
    }
    // Расписание, отсортированное по дню и времени
    void showSchedule() const {
        cout << "\nРАСПИСАНИЕ\n";
        vector<const Course*> v;
        for (auto& c : courses) v.push_back(c.get()); // Добавляем все курсы
        sort(v.begin(), v.end(), [](auto* a, auto* b) { // Сортируем их и возвращаем дни и время
            return tie(a->getDay(), a->getTime()) < tie(b->getDay(), b->getTime());
            });
        for (auto* c : v) cout << c->getDay() << " " << c->getTime() // Выводим расрисание
            << " | " << c->getType() << " " << c->getId() << "\n";
    }
    // Показывает всех студентов
    void showStudents() const {
        cout << "\nСТУДЕНТЫ\n";
        for (auto& s : students) { s.print(); cout << "---\n"; }
    }
    // Применение стратегии
    void evaluate(const string& sid, const string& cid, const GradingStrategy& strat) const {
        for (const auto& s : students) { 
            if (s.id == sid) { // Если id студента равно самому студенту
                auto it = s.grades.find(cid); // Ищем его оценки
                if (it == s.grades.end()) { cout << "Нет оценок.\n"; return; }
                cout << s.name << " / " << cid << " [" << strat.getName() << "]: "
                    << strat.evaluate(it->second) << "\n"; // Выводим студента и его оценки
                return;
            }
        }
        cout << "Студент не найден.\n";
    }
    // Сохраняем в файл
    bool saveToFile(const string& fname) const {
        ofstream f(fname);
        if (!f) return false;
        // Сохраняем курсы: id|type|day|time|room|param1|param2
        f << courses.size() << "\n";
        for (auto& c : courses) {
            f << c->getId() << "|" << c->getType() << "|" << c->getDay() << "|"
                << c->getTime() << "|";
            if (auto* l = dynamic_cast<const LectureCourse*>(c.get()))
                f << "L|" << l->getHours() << "|" << l->getSlides() << "\n";
            else if (auto* lab = dynamic_cast<const LabCourse*>(c.get()))
                f << "LAB|" << lab->getLabs() << "|" << lab->getSoftware() << "\n";
            else if (auto* e = dynamic_cast<const ExamCourse*>(c.get()))
                f << "E|" << e->getMaxPoints() << "|" << e->isOral() << "\n";
        }
        // Студенты
        f << students.size() << "\n";
        for (auto& s : students) {
            f << s.id << "|" << s.name << "|" << s.group << "|" << s.year << "\n";
            for (auto& [cid, marks] : s.grades) {
                f << "G|" << s.id << "|" << cid;
                for (double m : marks) f << "|" << m;
                f << "\n";
            }
        }
        return true;
    }
    // Загрузка из файла
    bool loadFromFile(const string& fname) {
        ifstream f(fname);
        if (!f) return false;
        courses.clear(); students.clear();
        int cCount = 0; f >> cCount;
        string line; getline(f, line);
        for (int i = 0; i < cCount; ++i) {
            getline(f, line);
            istringstream ss(line);
            string id, type, day, time, kind, p1, p2;
            getline(ss, id, '|'); getline(ss, type, '|');
            getline(ss, day, '|'); getline(ss, time, '|');
            getline(ss, kind, '|'); getline(ss, p1, '|'); getline(ss, p2, '|');
            if (kind == "L")
                courses.push_back(make_unique<LectureCourse>(
                    id, id, "?", day, time, "?", stoi(p1), p2 == "1"));
            else if (kind == "LAB")
                courses.push_back(make_unique<LabCourse>(
                    id, id, "?", day, time, "?", stoi(p1), p2));
            else
                courses.push_back(make_unique<ExamCourse>(
                    id, id, "?", day, time, "?", stoi(p1), p2 == "1"));
        }
        int sCount = 0; f >> sCount; getline(f, line);
        for (int i = 0; i < sCount; ++i) {
            getline(f, line);
            istringstream ss(line);
            string id, name, grp; int y;
            getline(ss, id, '|'); getline(ss, name, '|');
            getline(ss, grp, '|'); ss >> y;
            students.emplace_back(id, name, grp, y);
        }
        while (getline(f, line)) {
            if (line.rfind("G|", 0) == 0) {
                istringstream ss(line);
                string tag, sid, cid;
                getline(ss, tag, '|'); getline(ss, sid, '|'); getline(ss, cid, '|');
                if (auto* st = findStudent(sid)) {
                    string val;
                    while (getline(ss, val, '|'))
                        if (!val.empty()) st->addGrade(cid, stod(val));
                }
            }
        }
        return true;
    }

    void loadDemo() {
        courses.clear(); students.clear();
        addCourse(make_unique<LectureCourse>("101", "Алгоритмы", "Иванов",
            "Пн", "09:00", "А-101", 36, true));
        addCourse(make_unique<LabCourse>("102", "C++", "Петрова",
            "Вт", "11:30", "К-3", 8, "CLion"));
        addCourse(make_unique<ExamCourse>("201", "БД", "Сидоров",
            "Чт", "14:00", "Б-205", 100, true));
        addStudent(Student("1", "Алексей", "ИТ-21", 2));
        addStudent(Student("2", "Мария", "ИТ-21", 2));
        addGrade("1", "101", 85);
        addGrade("1", "101", 92);
        addGrade("2", "101", 78);
    }
};

// 5. МЕНЮ
int main() {
    setlocale(LC_ALL, "Russian");
    CourseSystem sys;
    int cmd = -1;
    while (true) {
        cout << "\n1-Демо | 2-Курсы | 3-Студенты | 4-Расписание | "
            "5-Оценка | 6-Оценить(ECTS) | 7-Сохранить | 8-Загрузить | 0-Выход\n> ";
        if (!(cin >> cmd)) { cin.clear(); cin.ignore(10000, '\n'); continue; }
        cin.ignore(10000, '\n');

        if (cmd == 0) break;
        else if (cmd == 1) { sys.loadDemo(); cout << "Демо загружено.\n"; }
        else if (cmd == 2) sys.showCourses();
        else if (cmd == 3) sys.showStudents();
        else if (cmd == 4) sys.showSchedule();
        else if (cmd == 5) {
            string s, c; double m;
            cout << "ID студента, ID курса, оценка: ";
            cin >> s >> c >> m; cin.ignore(10000, '\n');
            sys.addGrade(s, c, m);
        }
        else if (cmd == 6) {
            string s, c;
            cout << "ID студента, ID курса: ";
            cin >> s >> c; cin.ignore(10000, '\n');
            ECTSStrategy strategy;
            sys.evaluate(s, c, strategy);
        }
        else if (cmd == 7) {
            cout << (sys.saveToFile("data.txt") ? "Сохранено.\n" : "Ошибка.\n");
        }
        else if (cmd == 8) {
            cout << (sys.loadFromFile("data.txt") ? "Загружено.\n" : "Ошибка.\n");
        }
        else cout << "Неизвестная команда.\n";
    }
    return 0;
}