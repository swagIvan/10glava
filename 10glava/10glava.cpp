// Подключаем заголовочные файлы для ввода/вывода, манипуляторов, работы со временем и строк
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>   // для std::cout, std::cin, std::endl
#include <iomanip>    // для std::setw, std::setfill (форматирование вывода)
#include <ctime>      // для функций работы с системным временем (time, localtime)
#include <cstring>    // для работы со строками C-style (strcmp и т.д.)
#include <windows.h>
// ===================== 10.5 =====================
// Класс Time для демонстрации проблемы двух конструкторов
class Time105 {
private:
    int hours, minutes, seconds;  // часы, минуты, секунды
public:
    // Конструктор со значениями по умолчанию (h=0, m=0, s=0)
    // Этот конструктор может вызываться без аргументов: Time105 t;
    Time105(int h = 0, int m = 0, int s = 0) : hours(h), minutes(m), seconds(s) {}

    // ❌ Если раскомментировать следующий конструктор, возникнет неоднозначность:
    // Time105() {} // Компилятор не поймёт, вызывать Time105() или Time105(0,0,0)

    // Метод для вывода времени
    void print() const {
        std::cout << hours << ":" << minutes << ":" << seconds << std::endl;
    }
};

// ===================== 10.6 =====================
// Класс для демонстрации ошибки указания возвращаемого типа у конструктора/деструктора
class TestReturn {
public:
    // Правильный конструктор (без возвращаемого типа)
    TestReturn() {
        std::cout << "Конструктор вызван" << std::endl;
    }

    // Правильный деструктор (без возвращаемого типа)
    ~TestReturn() {
        std::cout << "Деструктор вызван" << std::endl;
    }

    // ❌ Если написать void TestReturn() {} — это будет не конструктор, а обычный метод
};

// ===================== 10.7 =====================
// Класс Date с поддержкой нескольких форматов и системной даты
class Date {
private:
    int day, month, year;  // день, месяц, год

    // Вспомогательная функция: возвращает название месяца по номеру
    const char* getMonthName(int m) const {
        const char* months[] = { "January", "February", "March", "April", "May", "June",
                                "July", "August", "September", "October", "November", "December" };
        return months[m - 1];  // массив индексируется с 0, а месяцы с 1
    }

public:
    // Конструктор по умолчанию: 1 января 2000 года
    Date() : day(1), month(1), year(2000) {}

    // Конструктор для формата: день месяц год (числами)
    Date(int d, int m, int y) : day(d), month(m), year(y) {}

    // Конструктор для формата "MM/DD/YY" (строка)
    Date(const char* dateStr) {
        // Парсим строку вида "MM/DD/YY"
        int m, d, y;
        sscanf(dateStr, "%d/%d/%d", &m, &d, &y);  // извлекаем числа
        month = m;
        day = d;
        year = y + 2000;  // предполагаем, что YY относится к 2000-м годам
    }

    // Конструктор для формата "Month Day, Year" (например "June 14, 1992")
    Date(const char* monthName, int d, int y) {
        // Массив названий месяцев для сопоставления
        const char* months[] = { "January", "February", "March", "April", "May", "June",
                                "July", "August", "September", "October", "November", "December" };
        month = 1;
        for (int i = 0; i < 12; i++) {
            if (strcmp(monthName, months[i]) == 0) {  // сравниваем строки
                month = i + 1;  // нашли номер месяца
                break;
            }
        }
        day = d;
        year = y;
    }

    // Конструктор, считывающий системную дату
    Date(bool useSystemTime) {
        if (useSystemTime) {
            time_t t = time(nullptr);          // получаем текущее время в секундах с 1970 года
            struct tm* now = localtime(&t);    // преобразуем в структуру с полями даты/времени
            day = now->tm_mday;                // день месяца (1-31)
            month = now->tm_mon + 1;           // месяц (0-11, поэтому +1)
            year = now->tm_year + 1900;        // годы с 1900, поэтому +1900
        }
        else {
            day = 1; month = 1; year = 2000;   // иначе значение по умолчанию
        }
    }

    // Вывод в формате "DDD YYYY" (день года и год)
    void printFormat1() const {
        // Простой расчёт дня года (без учёта високосности для краткости)
        int daysInMonth[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
        int dayOfYear = 0;
        for (int i = 0; i < month - 1; i++) {
            dayOfYear += daysInMonth[i];
        }
        dayOfYear += day;
        std::cout << dayOfYear << " " << year << std::endl;
    }

    // Вывод в формате "MM/DD/YY"
    void printFormat2() const {
        std::cout << std::setw(2) << std::setfill('0') << month << "/"
            << std::setw(2) << std::setfill('0') << day << "/"
            << (year % 100) << std::endl;  // последние две цифры года
    }

    // Вывод в формате "Month Day, Year"
    void printFormat3() const {
        std::cout << getMonthName(month) << " " << day << ", " << year << std::endl;
    }
};

// ===================== 10.8 =====================
// Класс SavingsAccount (сберегательный счёт)
class SavingsAccount {
private:
    double savingsBalance;  // текущая сумма на счету (у каждого объекта своя)
    static double annualInterestRate;  // годовая ставка (общая для всех)

public:
    // Конструктор: инициализирует баланс
    SavingsAccount(double balance) : savingsBalance(balance) {}

    // Расчёт месячного процента: balance += balance * rate / 12
    void calculateMonthlyInterest() {
        double monthlyInterest = savingsBalance * annualInterestRate / 12;
        savingsBalance += monthlyInterest;
    }

    // Статический метод для изменения общей процентной ставки
    static void modifyInterestRate(double newRate) {
        annualInterestRate = newRate;
    }

    // Метод для получения текущего баланса
    double getBalance() const {
        return savingsBalance;
    }
};

// Инициализация статического члена класса (обязательно вне класса)
double SavingsAccount::annualInterestRate = 0.0;

// ===================== 10.9 =====================
// Класс IntegerSet (множество целых чисел от 0 до 100)
class IntegerSet {
private:
    int set[101];  // массив: 1 если элемент в множестве, иначе 0 (индексы 0..100)

public:
    // Конструктор по умолчанию: пустое множество (все нули)
    IntegerSet() {
        for (int i = 0; i <= 100; i++) {
            set[i] = 0;  // обнуляем весь массив
        }
    }

    // Конструктор из массива: инициализирует множество числами из массива
    IntegerSet(int arr[], int size) {
        // Сначала создаём пустое множество
        for (int i = 0; i <= 100; i++) {
            set[i] = 0;
        }
        // Затем добавляем каждый элемент из массива (если он в диапазоне)
        for (int i = 0; i < size; i++) {
            if (arr[i] >= 0 && arr[i] <= 100) {
                set[arr[i]] = 1;
            }
        }
    }

    // Объединение множеств: новый элемент = 1, если в любом из исходных есть 1
    IntegerSet unionOfSets(const IntegerSet& other) const {
        IntegerSet result;
        for (int i = 0; i <= 100; i++) {
            if (set[i] == 1 || other.set[i] == 1) {
                result.set[i] = 1;
            }
        }
        return result;
    }

    // Пересечение множеств: новый элемент = 1, только если в обоих исходных 1
    IntegerSet intersectionOfSets(const IntegerSet& other) const {
        IntegerSet result;
        for (int i = 0; i <= 100; i++) {
            if (set[i] == 1 && other.set[i] == 1) {
                result.set[i] = 1;
            }
        }
        return result;
    }

    // Добавление элемента k в множество
    void insertElement(int k) {
        if (k >= 0 && k <= 100) {
            set[k] = 1;
        }
    }

    // Удаление элемента m из множества
    void deleteElement(int m) {
        if (m >= 0 && m <= 100) {
            set[m] = 0;
        }
    }

    // Печать множества (числа через пробел, если пусто — "---")
    void printSet() const {
        bool empty = true;
        for (int i = 0; i <= 100; i++) {
            if (set[i] == 1) {
                std::cout << i << " ";
                empty = false;
            }
        }
        if (empty) {
            std::cout << "---";
        }
        std::cout << std::endl;
    }

    // Проверка на равенство двух множеств
    bool isEqualTo(const IntegerSet& other) const {
        for (int i = 0; i <= 100; i++) {
            if (set[i] != other.set[i]) {
                return false;  // нашли различие
            }
        }
        return true;  // все элементы совпадают
    }
};

// ===================== 10.10 =====================
// Модифицированный класс Time: внутреннее представление — секунды от полуночи
class Time {
private:
    int totalSeconds;  // количество секунд, прошедших с полуночи (0..86399)

public:
    // Конструктор с часами, минутами, секундами (как и раньше)
    Time(int hour = 0, int minute = 0, int second = 0) {
        // Проверка допустимых значений (упрощённо)
        if (hour < 0 || hour > 23) hour = 0;
        if (minute < 0 || minute > 59) minute = 0;
        if (second < 0 || second > 59) second = 0;
        totalSeconds = hour * 3600 + minute * 60 + second;
    }

    // Установка времени (интерфейс не изменился)
    void setTime(int hour, int minute, int second) {
        if (hour < 0 || hour > 23) hour = 0;
        if (minute < 0 || minute > 59) minute = 0;
        if (second < 0 || second > 59) second = 0;
        totalSeconds = hour * 3600 + minute * 60 + second;
    }

    // Получение часа
    int getHour() const {
        return totalSeconds / 3600;
    }

    // Получение минуты
    int getMinute() const {
        return (totalSeconds % 3600) / 60;
    }

    // Получение секунды
    int getSecond() const {
        return totalSeconds % 60;
    }

    // Вывод времени в формате HH:MM:SS (как и раньше)
    void printUniversal() const {
        std::cout << std::setw(2) << std::setfill('0') << getHour() << ":"
            << std::setw(2) << std::setfill('0') << getMinute() << ":"
            << std::setw(2) << std::setfill('0') << getSecond();
    }

    // Вывод в стандартном формате (как и раньше)
    void printStandard() const {
        int hour = getHour();
        std::cout << ((hour == 0 || hour == 12) ? 12 : hour % 12) << ":"
            << std::setw(2) << std::setfill('0') << getMinute() << ":"
            << std::setw(2) << std::setfill('0') << getSecond()
            << (hour < 12 ? " AM" : " PM");
    }
};

// ===================== Главная функция (драйвер для тестирования) =====================
int main() {
    setlocale(LC_ALL, "Russian");
    std::cout << "  10.5 Демонстрация проблемы двух конструкторов  \n";
    Time105 t1;        // работает, т.к. конструктор с параметрами по умолчанию
    t1.print();
    // Time105 t2();    // так нельзя (неоднозначность, если бы был второй конструктор)
    std::cout << "Ошибка возникнет, если добавить Time105() - неоднозначность вызова\n\n";

    std::cout << " 10.6 Конструктор/деструктор без возвращаемого типа  \n";
    TestReturn obj;    // вызов конструктора (автоматически)
    // obj.~TestReturn(); // деструктор вызовется автоматически при выходе из области видимости
    std::cout << "Конструктор и деструктор НЕ МОГУТ иметь возвращаемый тип (даже void)\n\n";

    std::cout << " 10.7 Класс Date с разными форматами \n";
    Date d1(15, 6, 2023);                // конструктор: 15 июня 2023
    Date d2("06/14/92");                 // конструктор из строки "MM/DD/YY"
    Date d3("June", 14, 1992);           // конструктор "Month Day, Year"
    Date d4(true);                       // конструктор с системной датой

    std::cout << "Формат DDD YYYY: "; d1.printFormat1();
    std::cout << "Формат MM/DD/YY: "; d1.printFormat2();
    std::cout << "Формат Month Day, Year: "; d1.printFormat3();
    std::cout << "Системная дата (MM/DD/YY): "; d4.printFormat2();
    std::cout << std::endl;

    std::cout << " 10.8 SavingsAccount  \n";
    SavingsAccount saver1(2000.00);
    SavingsAccount saver2(3000.00);

    SavingsAccount::modifyInterestRate(0.03);  // 3% годовых
    saver1.calculateMonthlyInterest();
    saver2.calculateMonthlyInterest();
    std::cout << "После 3%: Saver1 = $" << saver1.getBalance()
        << ", Saver2 = $" << saver2.getBalance() << std::endl;

    SavingsAccount::modifyInterestRate(0.04);  // 4% годовых
    saver1.calculateMonthlyInterest();
    saver2.calculateMonthlyInterest();
    std::cout << "После 4%: Saver1 = $" << saver1.getBalance()
        << ", Saver2 = $" << saver2.getBalance() << std::endl << std::endl;

    std::cout << "  10.9 IntegerSet  \n";
    int arr1[] = { 1, 3, 5, 7, 9 };
    int arr2[] = { 5, 6, 7, 8, 9 };
    IntegerSet setA(arr1, 5);
    IntegerSet setB(arr2, 5);

    std::cout << "Множество A: "; setA.printSet();
    std::cout << "Множество B: "; setB.printSet();

    IntegerSet unionSet = setA.unionOfSets(setB);
    std::cout << "Объединение: "; unionSet.printSet();

    IntegerSet intersectSet = setA.intersectionOfSets(setB);
    std::cout << "Пересечение: "; intersectSet.printSet();

    setA.insertElement(10);
    std::cout << "A после вставки 10: "; setA.printSet();

    setA.deleteElement(3);
    std::cout << "A после удаления 3: "; setA.printSet();

    std::cout << "setA == setA? " << (setA.isEqualTo(setA) ? "Да" : "Нет") << std::endl;

    std::cout << "\n  10.10 Time (секунды от полуночи)  \n";
    Time t(14, 30, 45);
    std::cout << "Универсальный формат: "; t.printUniversal(); std::cout << std::endl;
    std::cout << "Стандартный формат: "; t.printStandard(); std::cout << std::endl;
    std::cout << "Внутреннее представление (секунды): " << t.getHour() * 3600 + t.getMinute() * 60 + t.getSecond() << std::endl;
    std::cout << "Клиентский код не изменился, хотя реализация теперь на секундах\n";

    return 0;
}