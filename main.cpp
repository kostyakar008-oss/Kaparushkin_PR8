#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <set>
#include <iomanip>
#include <cstring>
#include <windows.h>

using namespace std;

struct Cinema {
    char name[40];          
    double ticketPrice;     
    char showTime[10];      
    char seatsAddress[20];  
    int seatsCount;         
};

vector<Cinema> cinemaList;

// ФУНКЦИИ ДЛЯ ЗАДАНИЯ 1 

void createTestFiles() {
    ofstream f1("input1.txt");
    f1 << "5 12 3 8 15 3"; 
    f1.close();

    ofstream f2("input2.txt");
    f2 << "9 3 14 5 1"; 
    f2.close();

    cout << "[Успешно]: Файлы input1.txt и input2.txt созданы!" << endl;
}

void executeTask1() {
    set<int> uniqueNumbers; 
    int number;

    ifstream file1("input1.txt");
    if (!file1.is_open()) {
        cout << "[Ошибка]: Не удалось открыть input1.txt! Сначала выберите пункт 1." << endl;
        return;
    }
    while (file1 >> number) {
        uniqueNumbers.insert(number);
    }
    file1.close();

    ifstream file2("input2.txt");
    if (file2.is_open()) {
        while (file2 >> number) {
            uniqueNumbers.insert(number);
        }
        file2.close();
    }

    ofstream outputFile("output_file.txt");
    if (!outputFile.is_open()) {
        cout << "[Ошибка]: Не удалось создать output_file.txt!" << endl;
        return;
    }

    cout << "Результат обработки чисел (уникальные по возрастанию):" << endl;
    for (int num : uniqueNumbers) {
        outputFile << num << " "; 
        cout << num << " ";       
    }
    cout << endl;
    outputFile.close();
    cout << "[Успешно]: Результат сохранен в файл output_file.txt" << endl;
}


// ФУНКЦИИ ДЛЯ ЗАДАНИЯ 2

void addCinemas() {
    int count;
    cout << "Сколько сеансов/кинотеатров хотите добавить? ";
    cin >> count;

    for (int i = 0; i < count; i++) {
        Cinema c;
        cout << "\nЗапись №" << i + 1 << endl;
        cout << "Название кинотеатра (латиницей): ";
        cin.ignore();
        cin.getline(c.name, 40);
        cout << "Цена билета: ";
        cin >> c.ticketPrice;
        cout << "Время сеанса (в формате ЧЧ:ММ): ";
        cin.ignore();
        cin.getline(c.showTime, 10);
        cout << "Зал / Код мест: ";
        cin.getline(c.seatsAddress, 20);
        cout << "Количество мест: ";
        cin >> c.seatsCount;
        
        cinemaList.push_back(c);
    }
    cout << "[Успешно]: Данные добавлены в массив!" << endl;
}

void printTable(const vector<Cinema>& list) {
    if (list.empty()) {
        cout << "Таблица пуста. Заполните её или загрузите из файла." << endl;
        return;
    }

    cout << "\n" << setfill('-') << setw(85) << "-" << setfill(' ') << endl;
    cout << "|" << setw(20) << "Название" 
         << "|" << setw(14) << "Цена билета" 
         << "|" << setw(14) << "Время сеанса" 
         << "|" << setw(16) << "Зал/Места" 
         << "|" << setw(14) << "Кол-во мест" << "|" << endl;
    cout << setfill('-') << setw(85) << "-" << setfill(' ') << endl;

    for (const auto& c : list) {
        cout << "|" << setw(20) << c.name 
             << "|" << setw(14) << fixed << setprecision(2) << c.ticketPrice 
             << "|" << setw(14) << c.showTime 
             << "|" << setw(16) << c.seatsAddress 
             << "|" << setw(14) << c.seatsCount << "|" << endl;
    }
    cout << setfill('-') << setw(85) << "-" << setfill(' ') << endl;
}
void findCinemaByName() {
    if (cinemaList.empty()) {
        cout << "Массив пуст!" << endl;
        return;
    }
    char searchName[40];
    cout << "Введите название кинотеатра для поиска: ";
    cin.ignore();
    cin.getline(searchName, 40);

    bool found = false;
    for (const auto& c : cinemaList) {
        if (strcmp(c.name, searchName) == 0) {
            if (!found) {
                cout << "\nРезультаты поиска:" << endl;
                found = true;
            }
            cout << "Кинотеатр: " << c.name << " | Цена: " << c.ticketPrice 
                 << " | Время: " << c.showTime << " | Зал: " << c.seatsAddress 
                 << " | Места: " << c.seatsCount << endl;
        }
    }
    if (!found) cout << "Кинотеатр с таким названием не найден." << endl;
}

void saveToTextFile() {
    ofstream out("cinemas.txt");
    if (!out.is_open()) {
        cout << "Ошибка открытия текстового файла!" << endl;
        return;
    }
    for (const auto& c : cinemaList) {
        out << c.name << "\n" << c.ticketPrice << " " << c.showTime << " " << c.seatsAddress << " " << c.seatsCount << "\n";
    }
    out.close();
    cout << "[Успешно]: Данные сохранены в текстовый файл cinemas.txt!" << endl;
}

void loadFromTextFile() {
    ifstream in("cinemas.txt");
    if (!in.is_open()) {
        cout << "Текстовый файл не найден!" << endl;
        return;
    }
    cinemaList.clear();
    Cinema c;
    while (in.getline(c.name, 40)) {
        in >> c.ticketPrice >> c.showTime >> c.seatsAddress >> c.seatsCount;
        in.ignore();
        cinemaList.push_back(c);
    }
    in.close();
    cout << "[Успешно]: Данные загружены из cinemas.txt! Нажмите пункт 4 для просмотра." << endl;
}

void saveToBinaryFile() {
    ofstream out("cinemas.bin", ios::binary);
    if (!out.is_open()) {
        cout << "Ошибка создания бинарного файла!" << endl;
        return;
    }
    for (const auto& c : cinemaList) {
        out.write((char*)&c, sizeof(Cinema));
    }
    out.close();
    cout << "[Успешно]: Данные записаны в бинарный файл cinemas.bin!" << endl;
}

void loadFromBinaryFile() {
    ifstream in("cinemas.bin", ios::binary);
    if (!in.is_open()) {
        cout << "Бинарный файл не найден!" << endl;
        return;
    }
    cinemaList.clear();
    Cinema c;
    while (in.read((char*)&c, sizeof(Cinema))) {
        cinemaList.push_back(c);
    }
    in.close();
    cout << "[Успешно]: Данные загружены из cinemas.bin! Нажмите пункт 4 для просмотра." << endl;
}

// фильтр: Сеанс после 20:00 и цена < 550
void filterBinaryCinemas() {
    ifstream in("cinemas.bin", ios::binary);
    if (!in.is_open()) {
        cout << "Ошибка: Сначала нужно создать бинарный файл (Пункт 8)!" << endl;
        return;
    }

    Cinema c;
    vector<Cinema> filteredList;
    
    while (in.read((char*)&c, sizeof(Cinema))) {
        // Проверяем условие: Время сеанса > "20:00" И цена < 550
        if (strcmp(c.showTime, "20:00") > 0 && c.ticketPrice < 550.0) {
            filteredList.push_back(c);
        }
    }
    in.close();

    cout << "\nРезультат анализа бинарного файла (Сеансы после 20:00 и билет < 550):" << endl;
    printTable(filteredList);
}


int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    int choice;
    do {
        cout << "\n=======================================================" << endl;
        cout << "===          ПРАКТИЧЕСКАЯ РАБОТА №8 (Меню)          ===" << endl;
        cout << "=======================================================" << endl;
        cout << "--- ЗАДАНИЕ 1 (Работа с файлами чисел) ---" << endl;
        cout << "1. Создать тестовые файлы чисел (input1.txt, input2.txt)" << endl;
        cout << "2. Объединить файлы, убрать дубликаты и отсортировать" << endl;
        cout << "--- ЗАДАНИЕ 2 (Структуры: Вариант 15 - КИНОТЕАТРЫ) ---" << endl;
        cout << "3. Добавить информацию о сеансах с клавиатуры" << endl;
        cout << "4. Вывести текущую таблицу кинотеатров на экран" << endl;
        cout << "5. Найти кинотеатр по названию (Задание 1 для структур)" << endl;
        cout << "6. Сохранить массив в ТЕКСТОВЫЙ файл" << endl;
        cout << "7. Загрузить массив из ТЕКСТОВОГО файла" << endl;
        cout << "8. Сохранить массив в БИНАРНЫЙ файл" << endl;
        cout << "9. Загрузить массив из БИНАРНОГО файла" << endl;
        cout << "10. Анализ: Сеансы после 20:00 с ценой билета < 550" << endl;
        cout << "0. Выход из программы" << endl;
        cout << "=======================================================" << endl;
        cout << "Выберите действие: ";
        cin >> choice;
        cout << endl;

        switch (choice) {
            case 1: createTestFiles(); break;
            case 2: executeTask1(); break;
            case 3: addCinemas(); break;
            case 4: printTable(cinemaList); break;
            case 5: findCinemaByName(); break;
            case 6: saveToTextFile(); break;
            case 7: loadFromTextFile(); break;
            case 8: saveToBinaryFile(); break;
            case 9: loadFromBinaryFile(); break;
            case 10: filterBinaryCinemas(); break;
            case 0: cout << "Выход выполнен." << endl; break;
            default: cout << "Неверный пункт меню!" << endl;
        }
    } while (choice != 0);

    return 0;
}