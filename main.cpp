// Практическая работа №2
// Дисциплина: Структуры и алгоритмы обработки данных
// Тема: Внешние структуры данных: текстовый и двоичный файлы

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>
#include <Windows.h>

using namespace std;

// ===================== Функции для первого задания (текстовый файл) =====================

int fileCreate(string filename, int numLines, int amountOfNums)
{
    fstream file1(filename, ios::out);
    if (!file1.is_open()) return -1;

    for (int i = 0; i < numLines; i++)
    {
        for (int j = 0; j < amountOfNums; j++)
        {
            int randomNumber = rand() % 1000 + 1;
            if (j == 0) file1 << randomNumber;
            else file1 << " " << randomNumber;
        }
        if (i < (numLines - 1)) file1 << endl;
    }

    if (file1.good())
    {
        file1.close();
        return 0;
    }
    else
    {
        file1.close();
        return -2;
    }
}

int fileOutput(string filename, string line)
{
    fstream input(filename, ios::in);
    if (!input.is_open()) return -1;

    while (getline(input, line)) std::cout << line << endl;

    if (input.good())
    {
        input.close();
        return 0;
    }
    else
    {
        input.close();
        return -2;
    }
}

int addLineToEnd(string filename, int amountOfNums)
{
    fstream add(filename, ios::app | ios::out);
    if (!add.is_open()) return -1;

    add << endl;
    for (int i = 0; i < amountOfNums; i++)
    {
        int randomNum = rand() % 1000;
        if (i == 0) add << randomNum;
        else add << " " << randomNum;
    }

    if (add.good())
    {
        add.close();
        return 0;
    }
    else
    {
        add.close();
        return -2;
    }
}

int seekForNum(string filename, int searchNum, int counter, int& tempnum)
{
    fstream seek(filename, ios::in);
    if (!seek.is_open()) return -1;

    while (counter < searchNum)
    {
        seek >> tempnum;
        counter++;
    }

    if (seek.good())
    {
        seek.close();
        return 0;
    }
    else
    {
        seek.close();
        return -2;
    }
}

int numCounter(string filename, int& amount, int tempnum)
{
    fstream counter(filename, ios::in);
    if (!counter.is_open()) return -1;

    while (!counter.eof())
    {
        counter >> tempnum;
        amount++;
    }

    if (counter.good())
    {
        counter.close();
        return 0;
    }
    else
    {
        counter.close();
        return -2;
    }
}

int Task(string filename, int count, int sum, int order, int tempnum)
{
    fstream file2("file2.txt", ios::out);
    fstream file1(filename, ios::in);
    if (!file1.is_open() || !file2.is_open()) return -1;

    while (!file1.eof())
    {
        file1 >> tempnum;
        count++;
        sum = sum + tempnum;
        if (count == 10)
        {
            file2 << order << " " << sum << endl;
            count = 0;
            sum = 0;
            order++;
        }
    }

    if (file1.good() && file2.good())
    {
        file1.close();
        file2.close();
        return 0;
    }
    else
    {
        file1.close();
        file2.close();
        return -2;
    }
}

// ===================== Функции для второго задания (двоичный файл) =====================

struct DisciplineLoad
{
    int disciplineCode;
    int studyDirectionCode;
    char disciplineName[11];
    int semestr[2];
};

int toBinary(string binaryFileName, string textFileName)
{
    ifstream textFile(textFileName);
    ofstream binaryFile(binaryFileName, ios::binary);
    string line;
    if (!textFile.is_open() || !binaryFile.is_open())
    {
        return -1;
    }

    DisciplineLoad load;
    while (textFile >> load.disciplineCode >> load.studyDirectionCode >> load.disciplineName
        >> load.semestr[0] >> load.semestr[1])
    {
        binaryFile.write(reinterpret_cast<char*>(&load), sizeof(load));
    }

    if (textFile.good() || binaryFile.good())
    {
        textFile.close();
        binaryFile.close();
        return 0;
    }
    else
    {
        textFile.close();
        binaryFile.close();
        return -2;
    }
}

int toText(string binaryFileName, string textFileName)
{
    ifstream binaryFile(binaryFileName, ios::binary);
    ofstream textFile(textFileName);
    if (!textFile.is_open() || !binaryFile.is_open())
    {
        return -1;
    }

    DisciplineLoad load;
    while (binaryFile.read(reinterpret_cast<char*>(&load), sizeof(load)))
    {
        textFile << load.disciplineCode << " " << load.studyDirectionCode << " "
            << load.disciplineName << " " << load.semestr[0] << " " << load.semestr[1] << endl;
    }

    if (textFile.good() || binaryFile.good())
    {
        textFile.close();
        binaryFile.close();
        return 0;
    }
    else
    {
        textFile.close();
        binaryFile.close();
        return -2;
    }
}

int binOut(string binaryFileName)
{
    ifstream binaryFile(binaryFileName, ios::binary);
    if (!binaryFile.is_open()) return -1;

    DisciplineLoad load;
    while (binaryFile.read(reinterpret_cast<char*>(&load), sizeof(load)))
    {
        std::cout << "Код дисциплины: " << load.disciplineCode << " "
            << "Код направления подготовки: " << load.studyDirectionCode << " "
            << "Название дисциплины: " << setw(11) << load.disciplineName << " "
            << "Семестры проведения дисциплины: " << load.semestr[0] << " " << load.semestr[1] << endl;
    }

    if (binaryFile.good())
    {
        binaryFile.close();
        return 0;
    }
    else
    {
        binaryFile.close();
        return -2;
    }
}

int foundByInd(string binaryFileName, int ind)
{
    ifstream binaryFile(binaryFileName, ios::binary);
    if (!binaryFile.is_open()) return -1;

    DisciplineLoad load;
    binaryFile.seekg((ind - 1) * sizeof(DisciplineLoad));
    if (binaryFile.read(reinterpret_cast<char*>(&load), sizeof(load)))
    {
        std::cout << "Код дисциплины: " << load.disciplineCode << " "
            << "Код направления подготовки: " << load.studyDirectionCode << " "
            << "Название дисциплины: " << setw(11) << load.disciplineName << " "
            << "Семестры проведения дисциплины: " << load.semestr[0] << " " << load.semestr[1] << endl;
    }
    else std::cout << "Записи с таким номером не существует" << endl;

    if (binaryFile.good())
    {
        binaryFile.close();
        return 0;
    }
    else
    {
        binaryFile.close();
        return -2;
    }
}

int deleteByKey(string binaryFileName, int disciplineKey, int studyDirectionKey)
{
    fstream binaryFile(binaryFileName, ios::binary | ios::in);
    fstream tempFile("temp.bin", ios::binary | ios::out);
    if (!binaryFile.is_open() || !tempFile.is_open()) return -1;

    DisciplineLoad load, last;
    binaryFile.seekg(-1 * (sizeof(DisciplineLoad)), ios::end);
    binaryFile.read(reinterpret_cast<char*>(&last), sizeof(last));
    binaryFile.seekg(0, ios::beg);

    while (binaryFile.read(reinterpret_cast<char*>(&load), sizeof(load)))
    {
        if (load.disciplineCode == last.disciplineCode && load.studyDirectionCode == last.studyDirectionCode) break;

        if (load.disciplineCode == disciplineKey && load.studyDirectionCode == studyDirectionKey)
        {
            tempFile.write(reinterpret_cast<char*>(&last), sizeof(last));
        }
        else tempFile.write(reinterpret_cast<char*>(&load), sizeof(load));
    }

    if (binaryFile.good() && tempFile.good())
    {
        binaryFile.close();
        tempFile.close();
    }

    if (remove(binaryFileName.c_str()) == 0 && rename("temp.bin", binaryFileName.c_str()) == 0)
    {
        std::cout << "Запись с кодом дисциплины " << disciplineKey << " и кодом направления подготовки "
            << studyDirectionKey << " успешно удалена" << endl;
    }
    else
    {
        std::cout << "Не удалось удалить запись" << endl;
    }

    return 0;
}

int studyDirectionList(string binaryFileName, string disciplineName)
{
    fstream binaryFile(binaryFileName, ios::binary | ios::in);
    if (!binaryFile.is_open()) return -1;

    DisciplineLoad load;
    while (binaryFile.read(reinterpret_cast<char*>(&load), sizeof(load)))
    {
        if (load.disciplineName == disciplineName && load.semestr[0] != 0 && load.semestr[1] != 0)
        {
            std::cout << "Код направления подготовки: " << load.studyDirectionCode << " "
                << "Семестры преподавания: " << load.semestr[0] << " " << load.semestr[1] << endl;
        }
    }

    if (binaryFile.good())
    {
        binaryFile.close();
        return 0;
    }
    else
    {
        binaryFile.close();
        return -2;
    }
}

int swapRecords(string binaryFileName, int ind1, int ind2)
{
    fstream binaryFile(binaryFileName, ios::binary | ios::in | ios::out);
    if (!binaryFile.is_open()) return -1;

    DisciplineLoad load1, load2;
    binaryFile.seekg((ind1 - 1) * sizeof(DisciplineLoad));
    binaryFile.read(reinterpret_cast<char*>(&load1), sizeof(load1));

    binaryFile.seekg((ind2 - 1) * sizeof(DisciplineLoad));
    binaryFile.read(reinterpret_cast<char*>(&load2), sizeof(load2));

    binaryFile.seekg((ind1 - 1) * sizeof(DisciplineLoad));
    binaryFile.write(reinterpret_cast<char*>(&load2), sizeof(load2));

    binaryFile.seekg((ind2 - 1) * sizeof(DisciplineLoad));
    binaryFile.write(reinterpret_cast<char*>(&load1), sizeof(load1));

    if (binaryFile.good())
    {
        binaryFile.close();
        return 0;
    }
    else
    {
        binaryFile.close();
        return -2;
    }
}

// ===================== main =====================

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    int globalChoice = -1;

    while (globalChoice != 0)
    {
        std::cout << "\n\n1.Управление текстовым файлом(задание 1)\n"
            << "2.Управление двоичным файлом(задание 2)\n"
            << "0.Выход\n\n"
            << "Введите номер задания: ";
        cin >> globalChoice;

        if (globalChoice == 1)
        {
            srand(time(0));
            setlocale(LC_ALL, "Russian");
            int numLines = rand() % 10 + 3;
            int amountOfNums = rand() % 30 + 10;
            string filename;
            string line;

            std::cout << "Введите имя файла: ";
            cin >> filename;
            fileCreate(filename, numLines, amountOfNums);

            int choice1 = -1;
            while (choice1 != 0)
            {
                int amountOfNums2 = rand() % 20 + 1;
                int count = 0, sum = 0, order = 1, tempnum = 0;

                std::cout << "\n\n1: Вывести содержимое файла на экран\n"
                    << "2: Добавить строку в конец файла\n"
                    << "3: Найти число по его порядковому номеру\n"
                    << "4: Сосчитать количество чисел в файле\n"
                    << "5: Создать новый файл, строки которого содержат порядковый номер суммы и сумму каждого десятка чисел исходного файла\n"
                    << "6: Вывести содержимое нового файла\n"
                    << "0: Завершение работы программы\n\n";
                std::cout << "Выберите команду: ";
                cin >> choice1;

                switch (choice1)
                {
                case 1:
                    fileOutput(filename, line);
                    break;
                case 2:
                    addLineToEnd(filename, amountOfNums2);
                    break;
                case 3:
                {
                    int searchNum;
                    std::cout << "Введите номер искомого числа: ";
                    cin >> searchNum;
                    seekForNum(filename, searchNum, count, tempnum);
                    std::cout << searchNum << "-ое число в файле это: " << tempnum;
                    break;
                }
                case 4:
                    numCounter(filename, count, tempnum);
                    std::cout << endl << "Количество чисел в файле: " << count << endl;
                    break;
                case 5:
                    Task(filename, count, sum, order, tempnum);
                    break;
                case 6:
                    fileOutput("file2.txt", line);
                    break;
                case 0:
                    break;
                default:
                    std::cout << "Некорректные данные" << endl;
                    break;
                }
            }
        }
        else if (globalChoice == 2)
        {
            string binaryFileName;
            string Disciplines = "EnglishMathPhysic";
            size_t found;

            std::cout << "Введите имя двоичного файла: ";
            cin >> binaryFileName;
            fstream binaryFile(binaryFileName, ios::binary | ios::out);
            binaryFile.close();
            std::cout << endl << "Двоичный файл создан";

            int counter = 30;
            int choice2 = -1;
            while (choice2 != 0)
            {
                std::cout << "\n\n1.Перевести данных из текстового файла в двоичный\n"
                    << "2.Перевести данные из двоичного файла в текстовый\n"
                    << "3.Вывести содержиме двоичного файла\n"
                    << "4.Найти запись по её порядковому номеру в файле\n"
                    << "5.Удалить запись по ключу\n"
                    << "6.Вывести коды направлений подготовки, у которых заданная дисциплина преподаётся два семестра\n"
                    << "7.Поменять местами две записи, заданные номером\n"
                    << "0.Выход\n\n";
                std::cout << "Выберите функцию: ";
                cin >> choice2;
                std::cout << endl;

                string disciplineName = "-1";
                switch (choice2)
                {
                case 1:
                    toBinary(binaryFileName, "testFile.txt");
                    break;
                case 2:
                    toText(binaryFileName, "textFile.txt");
                    break;
                case 3:
                    binOut(binaryFileName);
                    break;
                case 4:
                {
                    int ind;
                    std::cout << "Введите номер записи(в файле " << counter << " записей): ";
                    cin >> ind;
                    while (ind > counter || ind < 1)
                    {
                        std::cout << "\nЗаписи с таким номером не существует, введите корректный номер: ";
                        cin >> ind;
                        std::cout << endl;
                    }
                    foundByInd(binaryFileName, ind);
                    break;
                }
                case 5:
                {
                    int disciplineKey, studyDirectionKey;
                    std::cout << "Введите код дисциплины(1-3): ";
                    cin >> disciplineKey;
                    std::cout << "Введите код направления подготовки(101-105): ";
                    cin >> studyDirectionKey;
                    while (disciplineKey < 1 || disciplineKey > 3 || studyDirectionKey < 101 || studyDirectionKey > 105)
                    {
                        std::cout << "Введены некорретные данные, введите данные повторно\n"
                            << "Введите код дисциплины: ";
                        cin >> disciplineKey;
                        std::cout << "Введите код направления подготовки: ";
                        cin >> studyDirectionKey;
                    }
                    deleteByKey(binaryFileName, disciplineKey, studyDirectionKey);
                    counter--;
                    break;
                }
                case 6:
                    std::cout << "Введите название дисциплины: ";
                    cin >> disciplineName;
                    found = Disciplines.find(disciplineName);
                    while (found == string::npos)
                    {
                        std::cout << "В списке нет дисциплины с таким названием, введите существующее название: ";
                        cin >> disciplineName;
                        found = Disciplines.find(disciplineName);
                    }
                    std::cout << endl;
                    studyDirectionList(binaryFileName, disciplineName);
                    break;
                case 7:
                {
                    int ind1, ind2;
                    std::cout << "Введите номер первой записи(В файле " << counter << " записей): ";
                    cin >> ind1;
                    std::cout << "Введите номер второй записи(В файле " << counter << " записей): ";
                    cin >> ind2;
                    while (ind1 == ind2 || ind1 > counter || ind1 < 1 || ind2 > counter || ind2 < 1)
                    {
                        std::cout << "Введены некорректные данные, введите номера записей повторно\n"
                            << "Введите номер первой записи: ";
                        cin >> ind1;
                        std::cout << "Введите номер второй записи: ";
                        cin >> ind2;
                        std::cout << endl;
                    }
                    swapRecords(binaryFileName, ind1, ind2);
                    std::cout << "Записи успешно перемещены";
                    break;
                }
                case 0:
                    break;
                default:
                    std::cout << "Функции с таким номером не существует";
                    break;
                }
            }
        }
        else if (globalChoice == 0) break;
        else std::cout << "Задания с таким номером не существует\n\n";
    }

    return 0;
}
