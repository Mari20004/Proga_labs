// Сделать нечётным

#include <iostream>
#include <cstring>
#include <cmath>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;


// 1. Размеры типов данных

void printTypeSizes() {
    cout << "===== 1. Размеры типов данных =====\n\n";
    cout << "Тип            Размер   Комментарий\n";
    cout << "---------------------------------------------------------------\n";
    cout << "bool           " << sizeof(bool)        << " байт   логическое значение (true / false)\n";
    cout << "char           " << sizeof(char)        << " байт   один символ\n";
    cout << "short int      " << sizeof(short int)   << " байт   короткое целое\n";
    cout << "int            " << sizeof(int)         << " байт   обычное целое\n";
    cout << "long int       " << sizeof(long int)    << " байт   длинное целое (4 в Windows, 8 в Linux)\n";
    cout << "long long      " << sizeof(long long)   << " байт   очень длинное целое\n";
    cout << "float          " << sizeof(float)       << " байт   вещественное, IEEE 754 binary32\n";
    cout << "double         " << sizeof(double)      << " байт   вещественное, IEEE 754 binary64\n";
    cout << "long double    " << sizeof(long double) << " байт   зависит от компилятора (8 в MSVC, 16 в GCC)\n";
    cout << "\n";
}

void printBitRange(unsigned long long bits, int from, int to)
{
    for (int i = from; i >= to; i--)
    {
        cout << ((bits >> i) & 1);
    }
}


// 2. Двоичное представление целого числа

void printIntBits(int number)
{
    unsigned int bits = number;

    cout << "int " << number << ":\n";
    cout << "  знак | значащие разряды\n";
    cout << "  ";
    printBitRange(bits, 31, 31);
    cout << "  | ";
    printBitRange(bits, 30, 24);
    cout << " ";
    printBitRange(bits, 23, 16);
    cout << " ";
    printBitRange(bits, 15, 8);
    cout << " ";
    printBitRange(bits, 7, 0);
    cout << "\n";
}
void printUnsignedBits(unsigned int number) {
    cout << "unsigned int " << number << " (знакового бита нет):\n  ";
    printBitRange(number, 31, 24);
    cout << " ";
    printBitRange(number, 23, 16);
    cout << " ";
    printBitRange(number, 15, 8);
    cout << " ";
    printBitRange(number, 7, 0);
    cout << "\n";
}



// Вспомогательная функция: что за значение хранится во float/double
string numberKind(unsigned long long exponent, unsigned long long mantissa, unsigned long long maxExponent) {
    if (exponent == 0 && mantissa == 0)
        return "ноль";
    if (exponent == 0)
        return "денормализованное число";
    if (exponent == maxExponent && mantissa == 0)
        return "бесконечность";
    if (exponent == maxExponent)
        return "NaN (не число)";
    return "нормализованное число";
}


//3 Двоичное представление float

void printFloatBits(float number)
{
    unsigned int bits;
    memcpy(&bits, &number, sizeof(number));
    unsigned int sign     = (bits >> 31) & 1;
    unsigned int exponent = (bits >> 23) & 0xFF;
    unsigned int mantissa = bits & 0x7FFFFF; 
    cout << "float " << number << ":\n";
    cout << "  знак | порядок  | мантисса\n";
    cout << "  ";
    printBitRange(bits, 31, 31);
    cout << "    | ";
    printBitRange(bits, 30, 23);
    cout << " | ";
    printBitRange(bits, 22, 0);
    cout << "\n";
    cout << "  знак = " << sign
         << ", порядок = " << exponent
         << " (без смещения: " << (int)exponent - 127 << ")"
         << ", мантисса = " << mantissa
         << "  ->  " << numberKind(exponent, mantissa, 255) << "\n";
}



// ПУНКТ 4 Двоичное представление double

void printDoubleBits(double number) {
    unsigned long long bits;
    memcpy(&bits, &number, sizeof(number));

    unsigned long long sign     = (bits >> 63) & 1;
    unsigned long long exponent = (bits >> 52) & 0x7FF;
    unsigned long long mantissa = bits & 0xFFFFFFFFFFFFFULL; 

    cout << "double " << number << ":\n";
    cout << "  знак | порядок     | мантисса\n";
    cout << "  ";
    printBitRange(bits, 63, 63);
    cout << "    | ";
    printBitRange(bits, 62, 52);
    cout << " | ";
    printBitRange(bits, 51, 0);
    cout << "\n";
    cout << "  знак = " << sign
         << ", порядок = " << exponent
         << " (без смещения: " << (long long)exponent - 1023 << ")"
         << "  ->  " << numberKind(exponent, mantissa, 2047) << "\n";
}



//5 Изменение произвольного бита


const int SET_BIT    = 1;
const int CLEAR_BIT  = 2;
const int INVERT_BIT = 3;


unsigned long long changeBit(unsigned long long bits, int index, int operation)
{
    unsigned long long mask = 1ULL << index;

    if (operation == SET_BIT)
        bits |= mask;
    else if (operation == CLEAR_BIT)
        bits &= ~mask;
    else if (operation == INVERT_BIT)
        bits ^= mask;

    return bits;
}

// Изменение бита в int
int changeBitInt(int number, int index, int operation) {
    unsigned int bits = number;
    bits = (unsigned int)changeBit(bits, index, operation);
    return (int)bits;
}

float changeBitFloat(float number, int index, int operation){
    unsigned int bits;
    memcpy(&bits, &number, sizeof(number));
    bits = (unsigned int)changeBit(bits, index, operation);
    float result;
    memcpy(&result, &bits, sizeof(result));
    return result;
}

double changeBitDouble(double number, int index, int operation) {
    unsigned long long bits;
    memcpy(&bits, &number, sizeof(number));
    bits = changeBit(bits, index, operation);
    double result;
    memcpy(&result, &bits, sizeof(result));
    return result;
}

// 7 Индивидуальное задание: "Сделать нечётным"



int makeOdd(int number){
    return number | 1;
}

void demoMakeOdd(int number){
    int result = makeOdd(number);
    cout << "До:\n";
    printIntBits(number);
    cout << "После (number | 1):\n";
    printIntBits(result);
    cout << "Итог: " << number << " -> " << result << "\n\n";
}

// 6. Демонстрация всего в main


int main()  {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    // ---------- 1. Размеры типов ----------
    printTypeSizes();

    // ---------- 2. Целые числа ----------
    cout << "===== 2. Двоичное представление целых чисел =====\n\n";
    printIntBits(5);
    printIntBits(-5);
    printIntBits(0);
    printIntBits(-1);
    printUnsignedBits(5);
    printUnsignedBits(4294967295u);
    cout << "\n";

    // ---------- 3. float ----------
    cout << "===== 3. Двоичное представление float =====\n\n";
    printFloatBits(3.14f);
    printFloatBits(-2.5f);
    printFloatBits(0.0f);
    printFloatBits(1e-40f);
    printFloatBits(INFINITY);
    cout << "\n";

    // ---------- 4. double ----------
    cout << "===== 4. Двоичное представление double =====\n\n";
    printDoubleBits(3.14);
    printDoubleBits(-2.5);
    printDoubleBits(0.0);
    printDoubleBits(1e-310);
    printDoubleBits(INFINITY);
    cout << "\n";

    // 5 Изменение битов
    cout << "===== 5. Изменение произвольного бита =====\n\n";

    cout << "-- Целые числа --\n";
    cout << "Установить бит 1 в числе 5:   5 -> " << changeBitInt(5, 1, SET_BIT) << "\n";
    cout << "Сбросить бит 0 в числе 5:     5 -> " << changeBitInt(5, 0, CLEAR_BIT) << "\n";
    cout << "Инвертировать бит 31 в 5:     5 -> " << changeBitInt(5, 31, INVERT_BIT) << "\n";
    cout << "Инвертировать бит 2 в -5:    -5 -> " << changeBitInt(-5, 2, INVERT_BIT) << "\n\n";

    cout << "-- float --\n";
    float f = 3.14f;
    float f2 = changeBitFloat(f, 31, INVERT_BIT);
    cout << "Инвертируем знаковый бит (31):\n";
    printFloatBits(f);
    printFloatBits(f2);
    float g = 1.5f;
    float g2 = changeBitFloat(g, 23, INVERT_BIT);
    cout << "Инвертируем младший бит порядка (23) - порядок уменьшается на 1, число делится на 2:\n";
    printFloatBits(g);
    printFloatBits(g2);
    cout << "\n";

    cout << "-- double --\n";
    double d = 2.5;
    double d2 = changeBitDouble(d, 63, SET_BIT);
    cout << "Устанавливаем знаковый бит (63) в 1:\n";
    printDoubleBits(d);
    printDoubleBits(d2);
    cout << "\n";

    cout << "===== 7. Индивидуальное задание: сделать число нечётным =====\n\n";
    demoMakeOdd(10);
    demoMakeOdd(7);
    demoMakeOdd(-4); 

    cout << "===== Проверка на своём числе =====\n\n";
    int number, index, operation;

    cout << "Введите целое число: ";
    cin >> number;
    printIntBits(number);

    cout << "Введите номер бита (0..31): ";
    cin >> index;
    if (index < 0 || index > 31)
    {
        cout << "Ошибка: номер бита должен быть от 0 до 31\n";
        return 0;
    }

    cout << "Операция (1 - установить, 2 - сбросить, 3 - инвертировать): ";
    cin >> operation;
    if (operation < 1 || operation > 3)
    {
        cout << "Ошибка: операция должна быть 1, 2 или 3\n";
        return 0;
    }

    int changed = changeBitInt(number, index, operation);
    cout << "Результат:\n";
    printIntBits(changed);

    cout << "\nСделаем исходное число нечётным:\n";
    demoMakeOdd(number);

    return 0;
}
