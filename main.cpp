/****************************************************************
*                    КАФЕДРА № 304 1 КУРС                       *
*---------------------------------------------------------------*
* Project Type : MacOS                                          *
* Project Name : Practica                                       *
* File Name    : main.cpp                                       *
* Language     : C/C++                                          *
* Programmer(s): Ильин С. А.                                    *
* Modified By  :                                                *
* Lit source   :                                                *
* Created      : 18/05/25                                       *
* Last Revision: 23/04/25                                       *
* Comment(s)   : Ознакомительная практика                       *
****************************************************************/

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

const char* fname = "/Users/serega_slime/Documents/практика/test9.txt"; // Подключение к файлу

// Структура для хранения записи о посадке
struct Landing 
{
    int FlightNumber; // Номер рейса
    string TailNumber; // Бортовой номер
    string Weight; // Вес груза
    string NumberOfContainers; // Количество контейнеров
}; // struct Landing 

struct Index //структура данных о рейсе
{
    int index; // Индекс
    int key; // Ключ
}; // struct Index

//Функция поиска длины строки
int FindLenStr(string& str);
//                  строка

// Функция для проверки соответствия номера рейса
bool checkFlightNamber(string& xFlightNamber);
//                            номер рейса

// Функция для проверки соответствия бортового номера
bool checkTailNumber(string& xTailNumber);
//                          бортовой номер

// Функция для проверки соответствия веса груза
bool checkWeight(string& xWeight);
//                      вес груза

// Функция проверки соответствия количества контейнеров
bool checkNumberOfContainers(string& xNumberOfContainers);
//                                количество контейнеров

// Функция разделения строки на элементы по пробелам
bool splitLine(string& line, string parts[4]);
//              строка         массив из 4 элементов

// Считывание строк с файла
int readFile(const char* fname, Landing records[], int maxRecords);
//          название файла     данные о полетах    количнство полетов

// Печать таблицы с данными
void print_data(Landing* xFlights, Index* xIndex, int xCount);
//          данные о полетах    массив индексов      количество полетов

// Счетчик количества строк в файле
int str_count(const string& xFNAME);
//                  название файла

// сортировка методом пузырька
void bubble_sort(Index* xIndex, int xSize);
//           массив индексов     размер входных данных

int main() 
{
    int flights_count; // кол-во полетов
    int recordsCount; // количество считанных полетов
    int err = -1;
    Landing* flights; // данные о рейсах
    Index* sort_index; // для индексной сортировки
    flights_count = str_count(fname); // определение кол-ва полетов
    if (flights_count == err) // если файл не найден
    {
        return 1;
    } // if
    flights = new Landing[flights_count];
    sort_index = new Index[flights_count];
    recordsCount = readFile(fname, flights, flights_count); //чтение данных с файла
    if (recordsCount == err) // если в данных ошибка
    {
        return 1;
    } // if
    for (int i = 0; i < recordsCount; i++) // Инициализация массива индексов
    {
        sort_index[i].index = i;
        sort_index[i].key = flights[i].FlightNumber; // или другое поле для сортировки
    } // for
    cout << "Успешно прочитано записей: " << recordsCount << endl;
    cout << "Исходные данные:" << endl;
    print_data(flights, sort_index, recordsCount); // печать данных до сортировки
    bubble_sort(sort_index, recordsCount); // сортировка
    cout << "Отсортированные данные:" << endl;
    print_data(flights, sort_index, recordsCount); // печать данных после сортировки 
    delete[] flights;
    delete[] sort_index;
    return 0;
} // main

//Функция поиска длины строки
int FindLenStr(string& str)
{
    int Len = 0; // Нулевое значение длины строки
    while (str[Len] != '\0') // Цикл до невидимого элемента строки
    {
        Len++;
    } // while
    return Len; // Возвращаем значение длины строки
} // int

// Функция для проверки соответствия номера рейса
bool checkFlightNamber(string& xFlightNamber)
{
    int Len = FindLenStr(xFlightNamber); // Поиск длины строки
    if (Len > 3) // Является ли номер рейса трехзначным числом
    {
        return false;
    } // if
    for (int i = 0; i<Len; i++) // Являются ли все симвлы цифрами
    {
        if (!(xFlightNamber[i] >= '0' && xFlightNamber[i] <= '9'))
        {
            return false;
        } // if
    } // for
    return true;
} //bool

// Функция для проверки соответствия бортового номера
bool checkTailNumber(string& xTailNumber)
{
    int Len = FindLenStr(xTailNumber); // Поиск длины строки
    if (Len != 6) // Проверка на количество символов в строке
    { 
        return false;
    } // if
    if (xTailNumber[1] != '-')  // Проверка, что второй символ в строке - дефис
    {
        return false;
    } // if
    if (!(xTailNumber[0] >= 'A' && xTailNumber[0] <= 'Z')) // Проверка, что первый элемент в строке - буква
    { 
        return false;
    } // if
    for (int i = 2; i < 6; i++) // Проверка, что все остальные элементы - цифры
    { 
        if (!(xTailNumber[i] >= '0' && xTailNumber[i] <= '9')) 
        {
            return false;
        } // if
    } // for
    return true;
} // bool

// Функция для проверки соответствия веса груза
bool checkWeight(string& xWeight)
{
    int Len = FindLenStr(xWeight); // Поиск длины строки
    int PointIdx = -1; // Флаг
    for (int i = 0; i<Len; i++) // Поиск индеса точки
    {
        if (xWeight[i]=='.')
        {
            PointIdx = i; // Запоминаем индекс точки
        } // if
    } // for
    for (int i = 0; i<PointIdx; i++) // Проверка элементов строки до точки
    {
        if (i>=2) // Проверка, что масса < 100 
        {
            return false;
        } // if
        if (!(xWeight[i] >= '0' && xWeight[i] <= '9')) // Проверка на буквы
        {
            return false;
        } // if
    } // for
    for (int i = PointIdx+1; i<Len; i++) // Проверка символов после точки
    {
        if (Len-i>3) // Проверка на 3 знака после запятой
        {
            return false;
        } // if
        if (!(xWeight[i] >= '0' && xWeight[i] <= '9')) // Проверка на буквы
        {
            return false;
        } // if
    } // for
    if (PointIdx == -1) // Если число целое
    {
        if (Len>2) // Проверка, что число < 100
        {
            return false;
        } // if
        for (int i = 0; i<Len; i++) // Проверка на буквы
        {
            if (!(xWeight[i] >= '0' && xWeight[i] <= '9'))
            {
                return false;
            } // if
        } // for
    } // if
    return true;
} // bool

// Функция проверки соответствия количества контейнеров
bool checkNumberOfContainers(string& xNumberOfContainers)
{
    int Len = FindLenStr(xNumberOfContainers); // Поиск длины строки
    if (Len>=3) // Проверка что число < 100
    {
        return false;
    } // if
    for (int i = 0; i<Len; i++) // Проверка на буквы
    {
        if (!(xNumberOfContainers[i] >= '0' && xNumberOfContainers[i] <= '9'))
        {
            return false;
        } // if
    } // for
    return true;
} // bool

// Функция разделения строки на элементы по пробелам
bool splitLine(string& line, string parts[4]) 
{
    int Len = FindLenStr(line); // Поиск длины строки
    string temp; // Временная строка для хранения данных
    int begin = 0; // Индекс начала строки
    int end; // Индекс конца строки
    int count = 0; // Счетчик
    for (int i = 0; i < Len; i++)
    {
        if (line[i] == ' ') // Поиск пробела
        {
            if (i > 0 && line[i - 1] == ' ') // Пропускаем лишние пробелы
            {
                begin = i + 1;  // Сдвигаем начало, если предыдущий символ тоже пробел
                continue;
            } // if
            if (count > 3) // Если элементов больше 4
            {
                return false;
            } // if
            end = i - 1; // Обновление индекса конца элемента
            for (int j = begin; j <= end; j++) 
            {
                temp += line[j]; // Запоминаем полученный элемент
            } // for
            parts[count] = temp; // Заполняем массив элементами
            count += 1; // Увеличиваем счетчик
            temp.clear(); // Отчищаем временную строку
            begin = i + 1; // Обновляем индекс начала элемента
        } // if
    } // for
    for (int i = begin; i < Len; i++)  // Добавляем последний элемент строки вручную
    {
        temp += line[i];
    } // for
    if (!temp.empty()) // Если элемент пустой
    {
        if (count > 3)  // Если уже 4 элемента, но осталось ещё слово
        {
            return false;
        } // if
        parts[count] = temp; // Добавляем послений элемент в массив
        count++; 
    } // if
    return true;
} // bool

// Считывание строк с файла
int readFile(const char* fname, Landing records[], int maxRecords) 
{
    ifstream fin(fname); // Чтение файла
    string line; // Строка
    int count = 0; // Счетчик
    string parts[4]; // массив 4 элементов строки
    string str;
    int result;
    int Len;
    while(getline(fin, line) && count < maxRecords) // Построчное считывание
    {
        if (!splitLine(line, parts)) // Если элементов больше 4
        {
            cout << "Ошибка в строке " << (count+1) << ": лишние элементы (должно быть 4 значения)\n";
            return -1;  // Прерываем чтение файла
        } // if
        if(!checkFlightNamber(parts[0])) // Проверка номера рейса
        {
            cout << "Ошибка в строке " << (count+1) << ": неверный номер рейса\n";
            return -1;  // Прерываем чтение файла
        } // if
        if(!checkTailNumber(parts[1])) // Проверка бортового номера
        {
            cout << "Ошибка в строке " << (count+1) << ": неверный бортовой номер\n";
            return -1;  // Прерываем чтение файла
        } // if
        if(!checkWeight(parts[2])) // Проверка веса груза
        {
            cout << "Ошибка в строке " << (count+1) << ": неверный вес груза\n";
            return -1;  // Прерываем чтение файла
        } // if
        if(!checkNumberOfContainers(parts[3])) // проверка количества контейнеров
        {
            cout << "Ошибка в строке " << (count+1) << ": неверное количество контейнеров\n";
            return -1;  // Прерываем чтение файла
        } // if
        for (int k = 0; k<4; k++) // Проаерка на пустые элементы
        {
            if (parts[k].empty())
            {
                cout << "Ошибка в строке " << (count+1) << ": не хватает данных\n";
                return -1;
            } // if
        } // for
        // Перевод строки в число
        str = parts[0]; 
        result = 0;
        Len = FindLenStr(str);
        for (int i = 0; i < Len; ++i) 
        {
            if (str[i] >= '0' && str[i] <= '9') 
            {
                result = result * 10 + (str[i] - '0');
            }
        }
        // Заполнение структуры
        records[count].FlightNumber = result;
        records[count].TailNumber = parts[1];
        records[count].Weight = parts[2];
        records[count].NumberOfContainers = parts[3];
        count++; // Увеличение счетчика
    } // while
    return count;
} // int

// Печать таблицы с данными
void print_data(Landing* xFlights, Index* xIndex, int xCount)
{
    int i = 0;
    //вывод шапки таблицы
    setlocale(LC_ALL, "C");
    cout << char(218) << setfill(char(196)) << setw(30)
        << char(194) << setfill(char(196)) << setw(30)
        << char(194) << setfill(char(196)) << setw(30)
        << char(194) << setfill(char(196)) << setw(30)
        << char(191) << endl;

    cout << setfill((char)32) << (char)179
        << setw(15);
    setlocale(LC_ALL, "RUSSIAN");
    cout <<"Номер рейса" << setw(19);
    setlocale(LC_ALL, "C");
    cout << (char)179 << setw(15);
    setlocale(LC_ALL, "RUSSIAN");
    cout << "Бортовой номер" << setw(16);
    setlocale(LC_ALL, "C");
    cout << (char)179 << setw(15);
    setlocale(LC_ALL, "RUSSIAN");
    cout << "Вес груза" << setw(21);
    setlocale(LC_ALL, "C");
    cout << (char)179 << setw(15);
    setlocale(LC_ALL, "RUSSIAN");
    cout << "Кол-во контейнеров" << setw(12);
    setlocale(LC_ALL, "C");
    cout << (char)179 << endl;
    cout << char(195) << setfill(char(196)) << setw(30)
        << char(197) << setfill(char(196)) << setw(30)
        << char(197) << setfill(char(196)) << setw(30)
        << char(197) << setfill(char(196)) << setw(30)
        << char(180) << endl;
    for (i = 0; i < xCount; i++)
    {//вывод основной части таблицы
        cout << setfill((char)32) << (char)179 << setw(15);
        setlocale(LC_ALL, "RUSSIAN");
        cout << xFlights[xIndex[i].index].FlightNumber << setw(15);
        setlocale(LC_ALL, "C");
        cout << (char)179 << setw(15);
        setlocale(LC_ALL, "RUSSIAN");
        cout << xFlights[xIndex[i].index].TailNumber << setw(15);
        setlocale(LC_ALL, "C");
        cout << (char)179 << setw(15);
        setlocale(LC_ALL, "RUSSIAN");
        cout << xFlights[xIndex[i].index].Weight << setw(15);
        setlocale(LC_ALL, "C");
        cout << (char)179 << setw(15);
        setlocale(LC_ALL, "RUSSIAN");
        cout << xFlights[xIndex[i].index].NumberOfContainers<< setw(15);
        setlocale(LC_ALL, "C");
        cout << (char)179 << endl;
    }
    //вывод нижней части таблицы таблицы
    cout << char(192) << setfill(char(196)) << setw(30)
        << char(193) << setfill(char(196)) << setw(30)
        << char(193) << setfill(char(196)) << setw(30)
        << char(193) << setfill(char(196)) << setw(30)
        << char(217) << endl;
} // void

// Счетчик количества строк в файле
int str_count(const string& xFNAME) 
{
    string str; // строка
    int count = 0; // счетчик
    ifstream file(xFNAME); // открытие файла
    if(!file) // проверка на существование файла
    {
        cout<<"Файл не найден";
        return -1;
    } // if
    while (!file.eof()) // если строка не пустая
    {
        getline(file, str); // считывание строки
        count++; // считаем количество строк
    } // while
    file.close(); // закрываем файл
    return count;
} // int

// сортировка методом пузырька
void bubble_sort(Index* xIndex, int xSize)
{
    int i, j;//счетчики
    int NPass;//кол-во проходов
    Index Temp;//буфер
    //NPass - потолок опускается до последних двух элементов
    for (NPass = 0; NPass < xSize - 1; NPass++)
    {
        //идем снизу до потолка ( >= NPass+1)
        for (j = xSize - 1; j > NPass; j--)
        {
            //сравниваем два соседних элемента - нижний [j]
            //и верхний [j-1]
            if (xIndex[j].key > xIndex[j - 1].key)  //левый меньше правого
            {
                //меняем элементы местами
                Temp = xIndex[j];
                xIndex[j] = xIndex[j - 1];
                xIndex[j - 1] = Temp;
            }//if
        }//for j
    }//NPass
} // void