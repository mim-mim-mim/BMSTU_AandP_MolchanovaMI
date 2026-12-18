// Вариант 3
#include <iostream>
using namespace std;

// Длина строки
int myStrLen(const char s[]) {
    int n = 0;
    while (s[n] != '\0')
        n++;
    return n;
}

// Переворот строки
void myReverse(char s[]) {
    int n = myStrLen(s);
    for (int i = 0; i < n / 2; i++) {
        char c = s[i];
        s[i] = s[n - 1 - i];
        s[n - 1 - i] = c;
    }
}

// Подсчёт слов
int countWords(const char s[]) {
    int n = 0;
    for (int i = 0; s[i] != '\0'; i++)
        if (s[i] != ' ' && (i == 0 || s[i - 1] == ' '))
            n++;
    return n;
}

// Поиск подстроки
int myStrStr(const char s[], const char t[]) {
    int n = myStrLen(s);
    int m = myStrLen(t);
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && s[i + j] == t[j])
            j++;
        if (j == m)
            return i;
    }
    return -1;
}

// Замена всех вхождений подстроки
bool replaceAll(char s[], const char t[],
                const char r[], int size) {
    char result[256];
    if (size < 1 || size > 256)
        return false;
    int i = 0, k = 0;
    int m = myStrLen(t);
    if (m == 0)
        return true;
    while (s[i] != '\0') {
        int pos = myStrStr(s + i, t);
        if (pos == -1)
            pos = myStrLen(s + i);
        for (int j = 0; j < pos; j++) {
            if (k >= size - 1)
                return false;
            result[k++] = s[i++];
        }
        if (s[i] == '\0')
            break;
        for (int j = 0; r[j] != '\0'; j++) {
            if (k >= size - 1)
                return false;
            result[k++] = r[j];
        }
        i += m;
    }
    result[k] = '\0';
    for (int j = 0; j <= k; j++)
        s[j] = result[j];
    return true;
}

// Слияние отсортированных массивов
void mergeSorted(const int a[], int n,
                 const int b[], int m, int c[]) {
    int i = 0, j = 0, k = 0;
    while (i < n && j < m) {
        if (a[i] <= b[j])
            c[k++] = a[i++];
        else
            c[k++] = b[j++];
    }
    while (i < n)
        c[k++] = a[i++];
    while (j < m)
        c[k++] = b[j++];
}

// Соединение строк
bool myConcat(char dest[], int size, const char src[]) {
    int n = myStrLen(dest);
    int m = myStrLen(src);
    if (n + m >= size)
        return false;
    for (int i = 0; i <= m; i++)
        dest[n + i] = src[i];
    return true;
}

// Проверка на палиндром
bool palindrome(const char s[]) {
    char a[256];
    int n = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        char c = s[i];
        if (c == ' ')
            continue;
        if (c >= 'A' && c <= 'Z')
            c = c + 32;
        a[n++] = c;
    }
    for (int i = 0; i < n / 2; i++)
        if (a[i] != a[n - 1 - i])
            return false;
    return true;
}

// Основная программа
int main() {
    int task;
    char s[256], t[256], r[256];
    cout << "1 - обработка строки, 2 - поиск и замена,\n";
    cout << "3 - слияние и конкатенация, 4 - палиндром\n";
    cout << "Номер: ";
    if (!(cin >> task))
        return 0;
    cin.ignore(10000, '\n');

    if (task == 1) {
        cout << "Строка: ";
        if (!cin.getline(s, 256))
            return 0;
        cout << "Длина: " << myStrLen(s) << endl;
        cout << "Слов: " << countWords(s) << endl;
        myReverse(s);
        cout << "Переворот: [" << s << "]" << endl;
    } else if (task == 2) {
        cout << "Строка: ";
        if (!cin.getline(s, 256))
            return 0;
        cout << "Шаблон: ";
        if (!cin.getline(t, 256))
            return 0;
        cout << "Замена: ";
        if (!cin.getline(r, 256))
            return 0;
        cout << "Индекс: " << myStrStr(s, t) << endl;
        if (!replaceAll(s, t, r, 256))
            cout << "Не хватает места" << endl;
        cout << "Результат: [" << s << "]" << endl;
    } else if (task == 3) {
        int a[] = {1, 3, 5};
        int b[] = {2, 3, 6, 8};
        int c[7];
        mergeSorted(a, 3, b, 4, c);
        cout << "Слияние: ";
        for (int i = 0; i < 7; i++)
            cout << c[i] << " ";
        cout << endl;
        char dest[10] = "Hello";
        char src[] = "1234";
        cout << "До: " << dest << endl;
        if (myConcat(dest, 10, src))
            cout << "После: " << dest << endl;
        if (!myConcat(dest, 10, "X"))
            cout << "Не хватает места: " << dest << endl;
    } else if (task == 4) {
        cout << "Строка: ";
        if (!cin.getline(s, 256))
            return 0;
        if (palindrome(s))
            cout << "Палиндром" << endl;
        else
            cout << "Не палиндром" << endl;
    }
    return 0;
}
