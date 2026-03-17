#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

using namespace std;

enum Speciality { COMPUTER_SCIENCE, INFORMATICS, MATH_ECON, PHYS_INFO, LABOR_TRAINING };

string specialityStr[] = { "Комп'ютерні науки", "Інформатика", "Мат. та економіка", "Фіз. та інформ.", "Трудове навчання" };

union Grade {
    int programming;      
    int numericalMethods; 
    int pedagogy;         
};

struct Student {
    string surname;
    int course;
    Speciality speciality;
    int physicsGrade;
    int mathGrade;
    Grade thirdGrade;
};

void create(Student* p, const int N);
void print(Student* p, const int N);
int countExcellentStudents(Student* p, const int N);
double calculatePhysicsFivePercentage(Student* p, const int N);

int main() {
    int N;
    cout << "Введіть кількість студентів: ";
    cin >> N;

    Student* p = new Student[N];

    create(p, N);
    print(p, N);

    cout << "--- Результати обчислень ---" << endl;
    cout << "Кількість студентів-відмінників: " << countExcellentStudents(p, N) << endl;
    cout << "Відсоток оцінок '5' з фізики: " << fixed << setprecision(2) << calculatePhysicsFivePercentage(p, N) << "%" << endl;

    delete[] p;
    return 0;
}

void create(Student* p, const int N) {
    int specIndex;
    for (int i = 0; i < N; i++) {
        cout << "\nСтудент № " << i + 1 << ":" << endl;
        cout << " Прізвище: "; cin >> p[i].surname;
        cout << " Курс: "; cin >> p[i].course;
        cout << " Спеціальність (0 - КН, 1 - ІНФ, 2 - МЕ, 3 - ФІ, 4 - ТН): "; 
        cin >> specIndex;
        p[i].speciality = (Speciality)specIndex;
        
        cout << " Оцінка з фізики: "; cin >> p[i].physicsGrade;
        cout << " Оцінка з математики: "; cin >> p[i].mathGrade;

        switch (p[i].speciality) {
        case COMPUTER_SCIENCE:
            cout << " Оцінка з програмування: "; cin >> p[i].thirdGrade.programming;
            break;
        case INFORMATICS:
            cout << " Оцінка з чисельних методів: "; cin >> p[i].thirdGrade.numericalMethods;
            break;
        default:
            cout << " Оцінка з педагогіки: "; cin >> p[i].thirdGrade.pedagogy;
            break;
        }
    }
}

void print(Student* p, const int N) {
    cout << "\n======================================================================================================================\n";
    cout << "| № | Прізвище    | Курс | Спеціальність      | Фізика | Матем. | Прогр. | Чис. мет. | Педагог. |\n";
    cout << "----------------------------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < N; i++) {
        cout << "| " << setw(1) << i + 1 << " ";
        cout << "| " << setw(12) << left << p[i].surname
             << "| " << setw(4) << right << p[i].course << " "
             << "| " << setw(19) << left << specialityStr[p[i].speciality]
             << "| " << setw(6) << right << p[i].physicsGrade << " "
             << "| " << setw(6) << right << p[i].mathGrade << " ";

        if (p[i].speciality == COMPUTER_SCIENCE)
            cout << "| " << setw(6) << p[i].thirdGrade.programming << " |          |          |";
        else if (p[i].speciality == INFORMATICS)
            cout << "|        | " << setw(9) << p[i].thirdGrade.numericalMethods << " |          |";
        else
            cout << "|        |           | " << setw(8) << p[i].thirdGrade.pedagogy << " |";
        
        cout << endl;
    }
    cout << "======================================================================================================================\n\n";
}

int countExcellentStudents(Student* p, const int N) {
    int count = 0;
    for (int i = 0; i < N; i++) {
        bool isExcellent = false;
        
        int thirdGradeVal;
        if (p[i].speciality == COMPUTER_SCIENCE) thirdGradeVal = p[i].thirdGrade.programming;
        else if (p[i].speciality == INFORMATICS) thirdGradeVal = p[i].thirdGrade.numericalMethods;
        else thirdGradeVal = p[i].thirdGrade.pedagogy;

        if (p[i].physicsGrade == 5 && p[i].mathGrade == 5 && thirdGradeVal == 5) {
            count++;
        }
    }
    return count;
}

double calculatePhysicsFivePercentage(Student* p, const int N) {
    if (N == 0) return 0.0;
    int count = 0;
    for (int i = 0; i < N; i++) {
        if (p[i].physicsGrade == 5) {
            count++;
        }
    }
    return (double)count / N * 100.0;
}
