#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <chrono>
#include <filesystem>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

bool isDigit(char c)
{
    return c >= '0' && c <= '9';
}

bool isLetter(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool isSpace(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

char upperLetter(char c)
{
    if (c >= 'a' && c <= 'z')
        return c - 'a' + 'A';
    return c;
}

char lowerLetter(char c)
{
    if (c >= 'A' && c <= 'Z')
        return c - 'A' + 'a';
    return c;
}

void printWords(const vector<string>& words)
{
    if (words.size() == 0)
        cout << "Подходящих слов нет";

    for (int i = 0; i < (int)words.size(); i++)
    {
        if (i > 0)
            cout << " ";
        cout << words[i];
    }
    cout << "\n";
}

bool readText(string& text)
{
    string choice;
    cout << "1 - с клавиатуры, 2 - из файла, 0 - выход: ";
    getline(cin, choice);

    if (choice == "1")
    {
        cout << "Введите от 1 до 50 слов (до 10 букв или цифр в каждом).\n";
        cout << "В конце поставьте точку: ";
        getline(cin, text);
    }
    else if (choice == "2")
    {
        string name;
        cout << "Имя файла (Enter - input.txt): ";
        getline(cin, name);
        if (name.length() == 0)
            name = "input.txt";

        ifstream file(filesystem::u8path(name));
        if (!file)
        {
            cout << "Не удалось открыть файл.\n";
            return false;
        }

        string line;
        text = "";
        while (getline(file, line))
        {
            if (text.length() > 0)
                text += " ";
            text += line;
        }
    }
    else
    {
        if (choice == "0")
            cin.setstate(ios::eofbit);
        else
            cout << "Такого варианта нет.\n";
        return false;
    }
    return true;
}

bool getWords(const string& text, vector<string>& words, ostream& messages = cout)
{
    int end = (int)text.length() - 1;
    while (end >= 0 && isSpace(text[end]))
        end--;

    if (end < 0 || text[end] != '.')
    {
        messages << "В конце строки должна стоять точка.\n";
        return false;
    }

    string word;
    for (int i = 0; i <= end; i++)
    {
        char c = text[i];
        if (isLetter(c) || isDigit(c))
        {
            word += c;
            if (word.length() > 10)
            {
                messages << "В слове больше 10 символов.\n";
                return false;
            }
        }
        else
        {
            if (!isSpace(c) && c != '.' && c != ',' && c != '!' && c != '?' &&
                c != ':' && c != ';' && c != '-' && c != '"' && c != '\'' &&
                c != '(' && c != ')')
            {
                messages << "Недопустимый символ. Используйте латиницу, цифры и знаки препинания.\n";
                return false;
            }
            if (word.length() > 0)
            {
                words.push_back(word);
                word = "";
            }
        }
    }

    if (words.size() < 1 || words.size() > 50)
    {
        messages << "Нужно ввести от 1 до 50 слов.\n";
        return false;
    }
    return true;
}

string editText(const string& text)
{
    string result;
    int i = 0;
    int n = (int)text.length();
    while (i < n)
    {
        if (isSpace(text[i]))
        {
            i++;
        }
        else if (isLetter(text[i]) || isDigit(text[i]))
        {
            if (result.length() > 0)
                result += ' ';

            bool change = text[i] >= 'a' && text[i] <= 'z';
            result += upperLetter(text[i]);
            i++;
            while (i < n && (isLetter(text[i]) || isDigit(text[i])))
            {
                result += change ? lowerLetter(text[i]) : text[i];
                i++;
            }
        }
        else
        {
            char sign = text[i];
            char lastSign = sign;
            int dots = 0;
            bool ellipsis = false;
            while (i < n && !isLetter(text[i]) && !isDigit(text[i]))
            {
                if (!isSpace(text[i]))
                    lastSign = text[i];
                if (text[i] == '.')
                {
                    dots++;
                    if (dots == 3)
                        ellipsis = true;
                }
                else
                    dots = 0;
                i++;
            }
            if (ellipsis)
                result += "...";
            else if (i == n && lastSign == '.')
                result += '.';
            else
                result += sign;
        }
    }
    return result;
}

vector<string> reverseWords(const vector<string>& words)
{
    vector<string> result;
    for (int i = (int)words.size() - 1; i >= 0; i--)
        result.push_back(words[i]);
    return result;
}

int compareWords(const string& a, const string& b)
{
    int i = 0;
    while (i < (int)a.length() && i < (int)b.length())
    {
        int difference = lowerLetter(a[i]) - lowerLetter(b[i]);
        if (difference != 0)
            return difference;
        i++;
    }
    return (int)a.length() - (int)b.length();
}

vector<string> alphabetWords(vector<string> words)
{
    for (int i = 1; i < (int)words.size(); i++)
    {
        string word = words[i];
        int j = i - 1;
        while (j >= 0 && compareWords(words[j], word) > 0)
        {
            words[j + 1] = words[j];
            j--;
        }
        words[j + 1] = word;
    }
    return words;
}

int countDigits(const string& word)
{
    int count = 0;
    for (char c : word)
        if (isDigit(c))
            count++;
    return count;
}

vector<string> wordsWithoutDigits(const vector<string>& words)
{
    vector<string> result;
    for (const string& word : words)
        if (countDigits(word) == 0)
            result.push_back(word);
    return result;
}

bool repeats(const string& word, int i)
{
    for (int j = i + 1; j < (int)word.length(); j++)
        if (lowerLetter(word[i]) == lowerLetter(word[j]))
            return true;
    return false;
}

vector<string> wordsWithRepeatedLetters(const vector<string>& words)
{
    vector<string> result;
    for (const string& word : words)
    {
        for (int i = 0; i < (int)word.length(); i++)
        {
            if (isLetter(word[i]) && repeats(word, i))
            {
                result.push_back(word);
                break;
            }
        }
    }
    return result;
}

vector<string> wordsWithRepeatedFirst(const vector<string>& words)
{
    vector<string> result;
    for (const string& word : words)
    {
        for (int i = 0; i < (int)word.length(); i++)
        {
            if (isLetter(word[i]))
            {
                if (repeats(word, i))
                    result.push_back(word);
                break;
            }
        }
    }
    return result;
}

vector<string> groupWords(const vector<string>& words)
{
    vector<string> letters, numbers, mixed;
    for (const string& word : words)
    {
        int count = countDigits(word);
        if (count == 0)
            letters.push_back(word);
        else if (count == (int)word.length())
            numbers.push_back(word);
        else
            mixed.push_back(word);
    }
    vector<string> result = letters;
    for (const string& word : numbers)
        result.push_back(word);
    for (const string& word : mixed)
        result.push_back(word);
    return result;
}

void printCapital(vector<string> words)
{
    for (string& word : words)
    {
        for (char& c : word)
        {
            if (isLetter(c))
            {
                c = upperLetter(c);
                break;
            }
        }
    }
    printWords(words);
}

void printLengths(const vector<string>& words)
{
    for (const string& word : words)
        cout << word << " - " << word.length() << "\n";
}

void removeSymbols(const vector<string>& words)
{
    string symbols;
    cout << "Введите удаляемые символы (регистр учитывается): ";
    getline(cin, symbols);

    vector<string> result;
    for (const string& word : words)
    {
        string newWord;
        for (char c : word)
        {
            bool remove = false;
            for (char symbol : symbols)
            {
                if (c == symbol)
                {
                    remove = true;
                    break;
                }
            }
            if (!remove)
                newWord += c;
        }
        if (newWord.length() > 0)
            result.push_back(newWord);
    }
    printWords(result);
}

void replaceDigits(vector<string> words)
{
    for (string& word : words)
        for (char& c : word)
            if (c >= '1' && c <= '9')
                c = 'a' + (c - '1');
    printWords(words);
}

void moveDigits(const vector<string>& words)
{
    for (const string& word : words)
    {
        string letters, digits;
        for (char c : word)
        {
            if (isDigit(c))
                digits += c;
            else
                letters += c;
        }
        cout << letters << digits << " ";
    }
    cout << "\n";
}

void printVertical(const vector<string>& words)
{
    for (const string& word : words)
    {
        for (char c : word)
            cout << c << "\n";
        cout << "\n";
    }
}

void printColumns(const vector<string>& words)
{
    int columns = 2;
    if (words.size() > 10)
        columns = 3;

    for (int i = 0; i < (int)words.size(); i++)
    {
        cout << right << setw(12) << words[i];
        if ((i + 1) % columns == 0 || i == (int)words.size() - 1)
            cout << "\n";
    }
}

vector<int> linearSearch(const string& text, const string& pattern)
{
    vector<int> result;
    int n = (int)text.length();
    int m = (int)pattern.length();
    if (m == 0 || m > n)
        return result;

    for (int i = 0; i <= n - m; i++)
    {
        int j = 0;
        while (j < m && text[i + j] == pattern[j])
            j++;
        if (j == m)
            result.push_back(i);
    }
    return result;
}

vector<int> makePrefix(const string& pattern)
{
    vector<int> prefix(pattern.length(), 0);
    int j = 0;
    for (int i = 1; i < (int)pattern.length(); i++)
    {
        while (j > 0 && pattern[i] != pattern[j])
            j = prefix[j - 1];
        if (pattern[i] == pattern[j])
            j++;
        prefix[i] = j;
    }
    return prefix;
}

vector<int> kmpSearch(const string& text, const string& pattern)
{
    vector<int> result;
    int m = (int)pattern.length();
    if (m == 0 || m > (int)text.length())
        return result;

    vector<int> prefix = makePrefix(pattern);
    int j = 0;
    for (int i = 0; i < (int)text.length(); i++)
    {
        while (j > 0 && text[i] != pattern[j])
            j = prefix[j - 1];
        if (text[i] == pattern[j])
            j++;
        if (j == m)
        {
            result.push_back(i - m + 1);
            j = prefix[j - 1];
        }
    }
    return result;
}

vector<int> makeGoodSuffix(const string& pattern)
{
    int m = (int)pattern.length();
    vector<int> shift(m + 1, 0);
    vector<int> border(m + 1);

    int i = m;
    int j = m + 1;
    border[i] = j;
    while (i > 0)
    {
        while (j <= m && pattern[i - 1] != pattern[j - 1])
        {
            if (shift[j] == 0)
                shift[j] = j - i;
            j = border[j];
        }
        i--;
        j--;
        border[i] = j;
    }

    j = border[0];
    for (i = 0; i <= m; i++)
    {
        if (shift[i] == 0)
            shift[i] = j;
        if (i == j)
            j = border[j];
    }
    return shift;
}

vector<int> boyerMooreSearch(const string& text, const string& pattern)
{
    vector<int> result;
    int n = (int)text.length();
    int m = (int)pattern.length();
    if (m == 0 || m > n)
        return result;

    int last[256];
    for (int i = 0; i < 256; i++)
        last[i] = -1;
    for (int i = 0; i < m; i++)
        last[(unsigned char)pattern[i]] = i;

    vector<int> goodSuffix = makeGoodSuffix(pattern);
    int i = 0;
    int known = 0;
    while (i <= n - m)
    {
        int j = m - 1;
        while (j >= known && pattern[j] == text[i + j])
            j--;

        if (j < known)
        {
            result.push_back(i);
            i += goodSuffix[0];
            known = m - goodSuffix[0];
        }
        else
        {
            int shift = j - last[(unsigned char)text[i + j]];
            if (shift < goodSuffix[j + 1])
                shift = goodSuffix[j + 1];
            i += shift;
            known = 0;
        }
    }
    return result;
}

void printPositions(const vector<int>& positions)
{
    if (positions.size() == 0)
        cout << "Нет вхождений";
    for (int index : positions)
        cout << index << " ";
    cout << "\n";
}

void searchText(const string& text)
{
    string pattern;
    cout << "Исходная строка: " << text << "\n";
    cout << "Введите подстроку (регистр учитывается): ";
    getline(cin, pattern);
    if (pattern.length() == 0)
    {
        cout << "Подстрока не должна быть пустой.\n";
        return;
    }

    vector<int> a = linearSearch(text, pattern);
    vector<int> b = kmpSearch(text, pattern);
    vector<int> c = boyerMooreSearch(text, pattern);
    cout << "Позиции считаются с нуля.\nЛинейный: ";
    printPositions(a);
    cout << "КМП:      ";
    printPositions(b);
    cout << "Бойер-Мур: ";
    printPositions(c);
    if (a == b && b == c)
        cout << "Результаты совпадают.\n";
    else
        cout << "Ошибка: результаты отличаются.\n";
}

double measureTime(const string& text, const string& pattern, int count,
                   vector<int> search(const string&, const string&))
{
    volatile size_t total = 0;
    auto start = chrono::steady_clock::now();
    for (int i = 0; i < count; i++)
        total = total + search(text, pattern).size();
    auto finish = chrono::steady_clock::now();
    chrono::duration<double, micro> time = finish - start;
    return time.count() / count;
}

void testSearch(const string& text, const string& pattern, int count)
{
    vector<int> a = linearSearch(text, pattern);
    vector<int> b = kmpSearch(text, pattern);
    vector<int> c = boyerMooreSearch(text, pattern);

    cout << setw(8) << text.length() << setw(5) << pattern.length()
         << setw(9) << a.size()
         << setw(13) << measureTime(text, pattern, count, linearSearch)
         << setw(11) << measureTime(text, pattern, count, kmpSearch)
         << setw(13) << measureTime(text, pattern, count, boyerMooreSearch)
         << (a == b && b == c ? "    да\n" : "    нет\n");
}

void compareTime()
{
    cout << "Среднее время одного поиска в мкс\n";
    cout << "   Текст  Обр.  Найдено     Линейный        КМП    Бойер-Мур  Совпали\n";
    cout << fixed << setprecision(3);
    for (int n : {1000, 10000, 100000})
    {
        int count = 10000000 / n;
        string text;
        for (int i = 0; i < n; i++)
            text += 'a' + i % 26;

        testSearch(text, "abcde", count);
        testSearch(text, "abcdefghijklmnopqrst", count);
    }

    string repeated;
    for (int i = 0; i < 100000; i++)
        repeated += 'a';
    testSearch(repeated, "aaaaaaaaaaaaaaaaaaab", 100);
    testSearch(repeated, "aaaaa", 100);
}

void printUnique(const vector<string>& words)
{
    vector<string> result;
    for (const string& word : words)
    {
        bool found = false;
        for (const string& saved : result)
        {
            if (compareWords(word, saved) == 0)
            {
                found = true;
                break;
            }
        }
        if (!found)
            result.push_back(word);
    }
    printWords(result);
}

bool checkWords(const string& text, bool expectedValid, const vector<string>& expected)
{
    vector<string> words;
    ostringstream messages;
    bool valid = getWords(text, words, messages);
    if (valid == expectedValid && words == expected)
        return true;
    cout << "Ошибка разбиения строки [" << text << "]\n" << messages.str();
    return false;
}

bool checkEdit(const string& text, const string& expected)
{
    string result = editText(text);
    if (result == expected)
        return true;
    cout << "Ошибка правки строки [" << text << "]. Получили [" << result
         << "], ожидали [" << expected << "]\n";
    return false;
}

bool checkSearch(const string& text, const string& pattern, const vector<int>& expected)
{
    vector<int> a = linearSearch(text, pattern);
    vector<int> b = kmpSearch(text, pattern);
    vector<int> c = boyerMooreSearch(text, pattern);
    if (a == expected && b == expected && c == expected)
        return true;
    cout << "Ошибка поиска образца [" << pattern << "] в строке [" << text << "]\n";
    return false;
}

int runTests()
{
    int errors = 0;
    if (!checkWords("", false, {})) errors++;
    if (!checkWords("   ", false, {})) errors++;
    if (!checkWords(".", false, {})) errors++;
    if (!checkWords("word.", true, {"word"})) errors++;
    if (!checkWords("word.   ", true, {"word"})) errors++;
    if (!checkWords("word!", false, {})) errors++;
    if (!checkWords("word!   ", false, {})) errors++;

    if (!checkEdit("word!", "Word!")) errors++;
    if (!checkEdit("word!   ", "Word!")) errors++;
    if (!checkEdit("word , word", "Word, Word")) errors++;
    if (!checkEdit("word...word", "Word... Word")) errors++;
    if (!checkEdit("word!!?", "Word!")) errors++;
    if (!checkEdit("word!!? next.", "Word! Next.")) errors++;
    if (!checkEdit("  word   .  ", "Word.")) errors++;
    if (!checkEdit("word. . .word.", "Word. Word.")) errors++;
    if (!checkEdit("word....! next.", "Word... Next.")) errors++;
    if (!checkEdit("!!?.", ".")) errors++;

    if (!checkSearch("aaaaaa", "aaa", {0, 1, 2, 3})) errors++;
    if (!checkSearch("abababab", "abab", {0, 2, 4})) errors++;
    if (!checkSearch("aaaaaaaa", "aaaaa", {0, 1, 2, 3})) errors++;
    if (!checkSearch("aaaaabaaaaa", "aaaaa", {0, 6})) errors++;
    if (!checkSearch("abababa", "aba", {0, 2, 4})) errors++;
    if (!checkSearch("xababcab", "abcab", {3})) errors++;
    if (!checkSearch("aaaaaa", "aaab", {})) errors++;
    if (!checkSearch("abc", "c", {2})) errors++;

    cout << "Проверка ввода, правки и поиска завершена. Ошибок: " << errors << "\n";
    return errors == 0 ? 0 : 1;
}

int main(int argc, char* argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    if (argc == 2 && string(argv[1]) == "--test")
        return runTests();

    cout << "===== Лабораторная работа №3. Обработка строк =====\n\n";
    string text;
    vector<string> words;
    string choice = "1";

    while (cin)
    {
        if (choice == "1")
        {
            string newText;
            vector<string> newWords;
            if (readText(newText) && getWords(newText, newWords))
            {
                text = newText;
                words = newWords;
            }
            if (words.size() == 0 || !cin)
                continue;
        }

        cout << "\nИсходная строка: " << text << "\n";
        cout << " 1. Ввести новую строку          2. Исправить текст\n";
        cout << "===== 3. Выборка слов =====\n";
        cout << "31. Обратный порядок           32. По алфавиту\n";
        cout << "33. Без цифр                   34. Одинаковые буквы\n";
        cout << "35. Повтор первой буквы        36. Разделить на группы\n";
        cout << "===== 4. Преобразование слов =====\n";
        cout << "41. Первая буква прописная     42. Длины слов\n";
        cout << "43. Удалить символы            44. Заменить цифры буквами\n";
        cout << "45. Перенести цифры в конец    46. Вывести вертикально\n";
        cout << "47. Вывести в колонки\n";
        cout << "===== 5. Поиск подстроки =====\n";
        cout << "51. Найти все вхождения        52. Сравнить время работы\n";
        cout << " 6. Удалить дубликаты слов      0. Выход\n";
        cout << "Введите номер пункта: ";
        if (!getline(cin, choice) || choice == "0")
            break;

        cout << "\n";
        if (choice == "1") continue;
        else if (choice == "2")
        {
            string edited = editText(text);
            vector<string> editedWords;
            if (getWords(edited, editedWords))
            {
                text = edited;
                words = editedWords;
                cout << text << "\n";
            }
        }
        else if (choice == "31") printWords(reverseWords(words));
        else if (choice == "32") printWords(alphabetWords(words));
        else if (choice == "33") printWords(wordsWithoutDigits(words));
        else if (choice == "34") printWords(wordsWithRepeatedLetters(words));
        else if (choice == "35") printWords(wordsWithRepeatedFirst(words));
        else if (choice == "36") printWords(groupWords(words));
        else if (choice == "41") printCapital(words);
        else if (choice == "42") printLengths(words);
        else if (choice == "43") removeSymbols(words);
        else if (choice == "44") replaceDigits(words);
        else if (choice == "45") moveDigits(words);
        else if (choice == "46") printVertical(words);
        else if (choice == "47") printColumns(words);
        else if (choice == "51") searchText(text);
        else if (choice == "52") compareTime();
        else if (choice == "6")  printUnique(words);
        else cout << "Такого пункта нет.\n";
    }

    return 0;
}
