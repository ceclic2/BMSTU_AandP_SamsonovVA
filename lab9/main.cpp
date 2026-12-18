#include <clocale>
#include <iostream>
using namespace std;

const int kBufferSize = 256;

int myStrLen(const char s[]) {
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

void myReverse(char s[]) {
    int n = myStrLen(s);
    int i = 0, j = n - 1;
    while (i < j) {
        char t = s[i];
        s[i] = s[j];
        s[j] = t;
        ++i;
        --j;
    }
    for (int k = 0; k < n - 1; k++) {
        unsigned char c1 = s[k];
        unsigned char c2 = s[k + 1];
        if (c1 >= 128 && c2 >= 128) {
            s[k] = c2;
            s[k + 1] = c1;
            k++;
        }
    }
}

int countWords(const char s[]) {
    int len = myStrLen(s);
    int words = 0, i = 0;
    while (i < len) {
        while (i < len && s[i] == ' ') ++i;
        if (i < len) ++words;
        while (i < len && s[i] != ' ') ++i;
    }
    return words;
}

void swapCase(char s[]) {
    const int kCaseOffset = 'a' - 'A';
    for (int i = 0; s[i] != '\0'; ++i) {
        if (s[i] >= 'a' && s[i] <= 'z')
            s[i] = s[i] - kCaseOffset;
        else if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] = s[i] + kCaseOffset;
    }
}

int myStrStr(const char s[], const char t[]) {
    int n = myStrLen(s);
    int m = myStrLen(t);
    if (m == 0) return 0;
    for (int i = 0; i + m <= n; ++i) {
        int j = 0;
        while (j < m && s[i + j] == t[j]) ++j;
        if (j == m) return i;
    }
    return -1;
}

bool replaceAll(char s[], int size, const char t[], const char r[]) {
    int m = myStrLen(t);
    int k = myStrLen(r);
    if (m == 0) return false;

    char buf[kBufferSize];
    int len = 0;
    int i = 0;
    while (s[i] != '\0') {
        if (myStrStr(s + i, t) == 0) {
            if (len + k >= size) return false;
            for (int j = 0; j < k; ++j) buf[len++] = r[j];
            i += m;
        } else {
            if (len + 1 >= size) return false;
            buf[len++] = s[i++];
        }
    }
    buf[len] = '\0';
    for (int j = 0; j <= len; ++j) s[j] = buf[j];
    return true;
}

void mergeSorted(const int a[], int n, const int b[], int m, int c[]) {
    int i = 0, j = 0, k = 0;
    while (i < n && j < m) {
        if (a[i] <= b[j]) c[k++] = a[i++];
        else c[k++] = b[j++];
    }
    while (i < n) c[k++] = a[i++];
    while (j < m) c[k++] = b[j++];
}

bool myConcat(char dest[], int size, const char src[]) {
    int ld = myStrLen(dest);
    int ls = myStrLen(src);
    if (ld + ls > size - 1) return false;
    for (int i = 0; i < ls; ++i) dest[ld + i] = src[i];
    dest[ld + ls] = '\0';
    return true;
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    char s[kBufferSize];
    cout << "Введите строку: ";
    cin.getline(s, kBufferSize);

    cout << "Длина: " << myStrLen(s) << '\n';
    cout << "Слов:  " << countWords(s) << '\n';

    char copy[kBufferSize];
    for (int i = 0; s[i] != '\0'; ++i) copy[i] = s[i];
    copy[myStrLen(s)] = '\0';

    char pattern[kBufferSize];
    cout << "Введите подстроку для поиска: ";
    cin.getline(pattern, kBufferSize);
    cout << "Индекс вхождения: " << myStrStr(s, pattern) << '\n';

    char repl[kBufferSize];
    for (int i = 0; s[i] != '\0'; ++i) repl[i] = s[i];
    repl[myStrLen(s)] = '\0';
    char from[kBufferSize];
    char to[kBufferSize];
    cout << "Введите подстроку для замены: ";
    cin.getline(from, kBufferSize);
    cout << "Введите замену: ";
    cin.getline(to, kBufferSize);
    if (replaceAll(repl, kBufferSize, from, to))
        cout << "Замена: " << repl << '\n';
    else
        cout << "Замена: ошибка\n";

    myReverse(s);
    cout << "Перевёрнутая: " << s << '\n';

    swapCase(copy);
    cout << "Со сменой регистра: " << copy << '\n';

    int n = 0, m = 0;
    cout << "Введите размеры массивов: ";
    cin >> n >> m;
    if (n <= 0 || m <= 0) return 1;
    int *a = new int[n];
    int *b = new int[m];
    int *c = new int[n + m];
    cout << "Введите первый отсортированный массив: ";
    for (int i = 0; i < n; ++i) cin >> a[i];
    cout << "Введите второй отсортированный массив: ";
    for (int i = 0; i < m; ++i) cin >> b[i];
    mergeSorted(a, n, b, m, c);
    cout << "Слияние: ";
    for (int i = 0; i < n + m; ++i) cout << c[i] << " ";
    cout << '\n';

    cin.ignore(kBufferSize, '\n');
    char dest[32];
    char src[32];
    cout << "Введите строку-приёмник: ";
    cin.getline(dest, 32);
    cout << "Введите строку для добавления: ";
    cin.getline(src, 32);
    cout << "Конкатенация: ";
    if (myConcat(dest, 32, src)) cout << dest << '\n';
    else cout << "не хватает места\n";

    delete[] a;
    delete[] b;
    delete[] c;
    return 0;
}
