# Работа с текст, C-низове (`char[]` / `char*`) и файлове в C++

> Основният фокус е върху **C-низовете**: масиви от `char` и указатели `char*`. `std::string` е показан накратко в Част 2, само за основните му възможности.

---

## Част 1. Символи и C-низове

### 1.1. Типът `char`

`char` пази **един символ**. Всъщност това е малко цяло число, ASCII кодът на символа.

```cpp
char c = 'A';          // единични кавички за символ
std::cout << (int)c;   // 65
char next = c + 1;     // 'B'
```

| Символи | Кодове |
|---|---|
| `'0'`–`'9'` | 48–57 |
| `'A'`–`'Z'` | 65–90 |
| `'a'`–`'z'` | 97–122 |

```cpp
int value = '7' - '0';        // 7  (цифра -> число)
char digit = 3 + '0';         // '3' (число -> цифра)
char lower = 'G' - 'A' + 'a'; // 'g' (главна -> малка)
```

### 1.2. Основни функции

```cpp
bool isDigit(char c) { return c >= '0' && c <= '9'; }
bool isLower(char c) { return c >= 'a' && c <= 'z'; }
char toUpper(char c) { return isLower(c) ? c - 'a' + 'A' : c; }
```

### 1.3. Какво е C-низ

C-низът е **масив от `char`, който завършва със символа `'\0'`** (терминираща нула, ASCII код 0). Този символ отбелязва края на низа и всички функции разчитат на него.

```cpp
char word[6] = "Hello";   // H e l l o \0  -> нужни са 6 клетки
char name[] = "Sof";      // размерът се изчислява автоматично: 4
char buf[100] = "";       // празен низ: buf[0] == '\0'
char manual[] = {'H', 'i', '\0'};  // ръчно — '\0' е задължителна
```

Разлика между **размер на масива** и **дължина на низа**:

```cpp
char s[100] = "Hi";
sizeof(s);   // 100 — байтове, заделени за масива
strlen(s);   // 2   — символи до '\0'
```

### 1.4. `char[]` срещу `char*`

```cpp
char arr[] = "Hello";        // масив в стека — копие на литерала, може да се променя
const char* ptr = "Hello";   // указател към литерал в паметта само за четене

arr[0] = 'J';   // OK -> "Jello"
// ptr[0] = 'J'; // ГРЕШКА — литералите не се променят (недефинирано поведение)
```

| | `char arr[]` | `const char* ptr` |
|---|---|---|
| Къде са данните | в самия масив | в литерала (само за четене) |
| Може ли да се променя съдържанието | да | не |
| Може ли да сочи другаде | не (`arr = ...` не се компилира) | да (`ptr = "Bye";`) |
| `sizeof` | размерът на масива | размерът на указателя (8 байта) |

**При подаване на функция масивът се превръща в указател.** Затова `sizeof` вътре във функцията дава размера на указателя:

```cpp
void f(char str[]) {      // същото като char* str
    sizeof(str);          // 8
}
```

### 1.5. Обхождане на C-низ

С индекс:

```cpp
for (int i = 0; str[i] != '\0'; i++) {
    std::cout << str[i];
}
```

С указател:

```cpp
for (const char* p = str; *p != '\0'; p++) {
    std::cout << *p;
}
```

Условието `*p != '\0'` често се записва съкратено като `*p`, защото `'\0'` е 0, тоест `false`.

### 1.6. Ръчна реализация на основните функции


```cpp
int myStrlen(const char* str) {
    if(dest==nullptr||src==nullptr) {
        return;
    }
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

void myStrcpy(char* dest, const char* src) {
    if(dest==nullptr||src==nullptr) {
        return;
    }
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void myStrcat(char* dest, const char* src) {
    if(dest==nullptr||src==nullptr) {
        return;
    }
    int len = myStrlen(dest);
    int i = 0;
    while (src[i] != '\0') {
        dest[len + i] = src[i];
        i++;
    }
    dest[len + i] = '\0';
}

int myStrcmp(const char* a, const char* b) {
     if(a==nullptr||b==nullptr) {
        return;
    }
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i]) {
        i++;
    }
    return a[i] - b[i];      // <0, 0 или >0
}
```

### 1.7. Функции от `<cstring>`

| Функция | Действие |
|---|---|
| `strlen(s)` | дължина (без `'\0'`) |
| `strcpy(dest, src)` | копира `src` в `dest` |
| `strncpy(dest, src, n)` | копира най-много `n` символа (може да **не** сложи `'\0'`!) |
| `strcat(dest, src)` | долепя `src` в края на `dest` |
| `strncat(dest, src, n)` | долепя най-много `n` символа и винаги слага `'\0'` |
| `strcmp(a, b)` | `<0`, `0`, `>0` — лексикографско сравнение |
| `strncmp(a, b, n)` | сравнява първите `n` символа |
| `strchr(s, c)` | указател към първото срещане на `c` или `nullptr` |
| `strrchr(s, c)` | указател към последното срещане на `c` |
| `strstr(s, sub)` | указател към първото срещане на `sub` или `nullptr` |

```cpp
#include <cstring>
char a[20] = "Hello";
strcat(a, " world");               // a == "Hello world"

if (strcmp(a, "Hello world") == 0) {
    std::cout << "Equal\n";
}

const char* found = strstr(a, "wor");
if (found != nullptr) {
    std::cout << "Position: " << (found - a);  // 6
}
```

### 1.8. Въвеждане и извеждане на C-низове

```cpp
char buffer[100];

std::cin >> buffer;              // една дума (до интервал); няма проверка за размер!

std::cin.getline(buffer, 100);   // цял ред, най-много 99 символа + '\0'
std::cin.getline(buffer, 100, ';'); // чете до ';' вместо до '\n'

char c;
std::cin.get(c);                 // един символ, включително интервал и '\n'

std::cout << buffer;             // извежда до '\0'
```

**Класически проблем при смесване на `>>` и `getline`:**

```cpp
int age;
char name[50];
std::cin >> age;               // въвеждаме "20\n" -> '\n' остава в буфера
std::cin.getline(name, 50);    // веднага прочита празен ред
```

Решение:

```cpp
std::cin >> age;
std::cin.ignore();             // прескача оставения '\n'
std::cin.getline(name, 50);
```

Ако редът е по-дълъг от буфера, `getline` чете колкото може и вдига `failbit`. Всички следващи четения се провалят, докато не се извика `std::cin.clear()`.

### 1.9. Преобразуване число ↔ C-низ

Със стандартни функции (`<cstdlib>`, `<cstdio>`):

```cpp
int n = atoi("42");
double d = atod("3.14");
```

Ръчно (често изискване в задачите):

```cpp
int toNumber(const char* str) {
    int result = 0;
    int i = 0;
    bool negative = false;
    if (str[0] == '-') {
        negative = true;
        i = 1;
    }
    while (str[i] >= '0' && str[i] <= '9') {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return negative ? -result : result;
}

void toString(int n, char* out) {     // out трябва да има място
    if (n == 0) { out[0] = '0'; out[1] = '\0'; return; }
    int i = 0;
    bool negative = n < 0;
    if (negative) n = -n;
    while (n > 0) {
        out[i++] = (n % 10) + '0';    // цифрите излизат отзад напред
        n /= 10;
    }
    if (negative) out[i++] = '-';
    out[i] = '\0';
    // обръщаме резултата
    for (int l = 0, r = i - 1; l < r; l++, r--) {
        char tmp = out[l]; out[l] = out[r]; out[r] = tmp;
    }
}
```

### 1.10. Динамични C-низове

Когато дължината не е известна предварително, паметта се заделя с `new`. Винаги **+1 за `'\0'`**.

```cpp
const char* src = "Hello";
char* copy = new char[strlen(src) + 1];
strcpy(copy, src);
// ... използване ...
delete[] copy;          // delete[], НЕ delete
```

Функция, която връща нов низ (извикващият отговаря за `delete[]`):

```cpp
char* concat(const char* a, const char* b) {
    int lenA = strlen(a);
    int lenB = strlen(b);
    char* result = new char[lenA + lenB + 1];
    strcpy(result, a);
    strcat(result, b);
    return result;
}

char* s = concat("Hello, ", "world");
std::cout << s;
delete[] s;
```

### 1.11. Масиви от низове

Статичен двумерен масив:

```cpp
char words[5][20];               // 5 думи, всяка до 19 символа
for (int i = 0; i < 5; i++) {
    std::cin >> words[i];
}
```

Масив от указатели към литерали:

```cpp
const char* days[] = {"Mon", "Tue", "Wed"};
std::cout << days[1];            // "Tue"
```

Динамичен масив от динамични низове:

```cpp
int count = 3;
char** names = new char*[count];
for (int i = 0; i < count; i++) {
    char buffer[100];
    std::cin >> buffer;
    names[i] = new char[strlen(buffer) + 1];
    strcpy(names[i], buffer);
}

// освобождаване — в обратен ред
for (int i = 0; i < count; i++) {
    delete[] names[i];
}
delete[] names;
```

### 1.12. Примери

**Обръщане на низ на място:**

```cpp
void reverse(char* str) {
    int left = 0;
    int right = strlen(str) - 1;
    while (left < right) {
        char tmp = str[left];
        str[left] = str[right];
        str[right] = tmp;
        left++;
        right--;
    }
}
```

**Броене на думи** (думите са разделени с един или повече интервала):

```cpp
int countWords(const char* str) {
    if(str==nullptr){
        return -1;
    }
    int count = 0;
    bool inWord = false;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ') {
            if (!inWord) {
                count++;
                inWord = true;
            }
        } else {
            inWord = false;
        }
    }
    return count;
}
```

**Броене на срещания на подниз чрез `strstr`:**

```cpp
int countOccurrences(const char* text, const char* pattern) {
    if(text==nullptr||pattern==nullptr){
        return -1;
    }
    int patternLen = strlen(pattern);
    if (patternLen == 0) return 0;
    int count = 0;
    const char* p = strstr(text, pattern);
    while (p != nullptr) {
        count++;
        p = strstr(p + patternLen, pattern);   // без застъпване
    }
    return count;
}
```

**Премахване на всички срещания на даден символ:**

```cpp
void removeChar(char* str, char c) {
    if(str==nullptr){
        return;
    }
    int write = 0;
    for (int read = 0; str[read] != '\0'; read++) {
        if (str[read] != c) {
            str[write++] = str[read];
        }
    }
    str[write] = '\0';
}
```

### ⚠️ Чести грешки при C-низове

1. **Няма място за `'\0'`.**
   ```cpp
   char s[5] = "Hello";               // ГРЕШКА: нужни са 6 байта
   char* copy = new char[strlen(src)]; // ГРЕШКА: липсва +1
   ```
2. **Сравнение с `==`.** Така се сравняват адреси, не съдържание.
   ```cpp
   if (a == b)            // ГРЕШНО
   if (strcmp(a, b) == 0) // правилно
   ```
3. **Присвояване с `=`.**
   ```cpp
   char s[10];
   s = "Hi";        // не се компилира
   strcpy(s, "Hi"); // правилно
   ```
4. **Забравена `'\0'` след ръчно копиране или обработка.** После `strlen` и `cout` четат извън масива и извеждат „боклук“.
5. **Връщане на указател към локален масив.**
   ```cpp
   char* bad() {
       char local[20] = "Hi";
       return local;    // масивът се унищожава при излизане от функцията
   }
   ```
   Правилно е да се върне `new char[...]` или да се подаде буфер като параметър.
8. **`delete` вместо `delete[]`** за масив, или изобщо липсващ `delete[]` (изтичане на памет).
9. **Препълване на буфера** при `strcpy`, `strcat` и `cin >> buffer`. Те не проверяват размера.
10. **`'a'` срещу `"a"`.** Първото е `char`, второто е низ от 2 байта (`a` и `\0`).
11. **Неинициализиран `char*`.**
    ```cpp
    char* p;
    std::cin >> p;   // пише на случаен адрес
    ```

---

## Част 2. `std::string` — основни възможности

`std::string` (от `<string>`) управлява паметта сам: расте автоматично, копира се с `=`, сравнява се с `==` и няма нужда от `'\0'` и `delete[]`.

```cpp
#include <string>
std::string s = "Hello";
std::string t = s;            // копие
s += " world";                // долепяне
bool eq = (s == t);           // сравнение по съдържание
std::string full = s + "!";
```

| Метод | Описание |
|---|---|
| `size()` / `length()` | брой символи |
| `empty()` | празен ли е |
| `s[i]` / `s.at(i)` | достъп до символ (`at` проверява границите) |
| `substr(pos, len)` | подниз от `pos` с **дължина** `len` |
| `find(str)` | позиция или `std::string::npos`, ако няма срещане |
| `insert`, `erase`, `replace` | вмъкване, изтриване, замяна |
| `c_str()` | връща `const char*` за работа с C функции |

```cpp
std::string s = "programming";
std::cout << s.substr(3, 4);          // "gram"
if (s.find("gram") != std::string::npos) { /* намерено */ }

std::string line;
std::getline(std::cin, line);         // цял ред

int n = std::stoi("42");
std::string num = std::to_string(15);

// Преобразуване в двете посоки
const char* cstr = s.c_str();         // string -> const char*
std::string fromC = "abc";            // const char* -> string
```

---

## Част 3. Работа с файлове

### 3.1. Потоци за файлове (`<fstream>`)

| Клас | Предназначение |
|---|---|
| `std::ifstream` | четене |
| `std::ofstream` | писане |
| `std::fstream` | четене и писане |

Работят **точно като `cin` и `cout`**: същите `>>`, `<<`, `getline`, `get`.

### 3.2. Отваряне и проверка

```cpp
#include <fstream>

std::ifstream in("data.txt");
if (!in.is_open()) {
    std::cerr << "Cannot open file!\n";
    return 1;
}
// ...
in.close();   // по избор — деструкторът затваря файла автоматично
```

Името на файла може да е C-низ, въведен от потребителя:

```cpp
char fileName[100];
std::cin >> fileName;
std::ifstream in(fileName);
```

### 3.3. Режими на отваряне

| Флаг | Значение |
|---|---|
| `std::ios::in` | четене |
| `std::ios::out` | писане (по подразбиране изтрива съдържанието) |
| `std::ios::app` | добавяне в края |
| `std::ios::trunc` | изтриване на съществуващо съдържание |
| `std::ios::binary` | двоичен режим |
| `std::ios::ate` | позициониране в края при отваряне |

```cpp
std::ofstream log("log.txt", std::ios::app);
std::fstream f("data.bin", std::ios::in | std::ios::out | std::ios::binary);
```

### 3.4. Писане в текстов файл

```cpp
std::ofstream out("students.txt");
if(!out){
    cout << "Cannot open file";
}
else{
char name[] = "Ivan";
out << name << " " << 20 << " " << 5.50 << '\n';
out << "Maria" << " " << 21 << " " << 6.00 << '\n';
}
```

### 3.5. Четене от текстов файл

**Стойност по стойност:**

```cpp
std::ifstream in("students.txt");
if(!in){
    cout <<"Cannot open file";
}
else{
char name[50];
int age;
double grade;
while (in >> name >> age >> grade) {   // условието проверява успеха на четенето
    std::cout << name << " " << age << " " << grade << '\n';
}
}
```

**Ред по ред:**

```cpp
char line[1024];
while (in.getline(line, 1024)) {
    std::cout << line << '\n';
}
```

**Символ по символ:**

```cpp
char c;
while (in.get(c)) {      // get чете и интервали, и нови редове
    std::cout << c;
}
```

**До разделител**

```cpp
char name[50], ageText[10], city[50];
while (in.getline(name, 50, ',') &&
       in.getline(ageText, 10, ',') &&
       in.getline(city, 50)) {           // последното поле — до '\n'
    int age = atoi(ageText);             // отделна функция за char[] -> int(написана ръчно)
    std::cout << name << " | " << age << " | " << city << '\n';
}
```

### 3.6. Пример: броене на редове, думи и символи

```cpp
#include <fstream>
#include <iostream>
#include <cstring>

int countWords(const char* str); // по-нагоре във файла

int main() {
    std::ifstream in("text.txt");
    if (!in) {
        std::cerr << "Error opening file\n";
        return 1;
    }

    int lines = 0, words = 0, chars = 0;
    char line[1024];
    while (in.getline(line, 1024)) {
        lines++;
        chars += strlen(line);
        words += countWords(line);
    }

    std::cout << lines << " " << words << " " << chars << '\n';
}
```

### 3.7. Състояние на потока

```cpp
int x;
if (!(in >> x)) {
    in.clear();                // нулираме грешката
    in.ignore(1000, '\n');     // прескачаме лошия ред
}
```

### 3.8. Двоични файлове

Двоичните файлове записват **байтовете от паметта** директно. По-бързо и компактно е, но файлът не е четим за човек.

```cpp
// Запис
int t = 3;
std::ofstream out("points.bin", std::ios::binary);
out.write(t);

// Четене
std::ifstream in("points.bin", std::ios::binary);
in.read(t);
```

**Динамичен `char*`** не може да се запише директно, защото ще се запише адресът, не текстът. Затова първо се записва дължината, после символите:

```cpp
void writeCString(std::ofstream& out, const char* str) {
    int len = strlen(str);
    out.write((const char*)&len, sizeof(len));
    out.write(str, len);
}

char* readCString(std::ifstream& in) {
    int len;
    in.read((char*)&len, sizeof(len));
    char* str = new char[len + 1];
    in.read(str, len);
    str[len] = '\0';           // задължително — във файла няма '\0'
    return str;                // извикващият прави delete[]
}
```


### ⚠️ Чести грешки при файлове

1. **Няма проверка дали файлът е отворен.** Програмата „тихо“ не прави нищо.
2. **`ofstream` без `ios::app`** изтрива старото съдържание.
3. **Твърде малък буфер за `getline`.** При по-дълъг ред потокът минава в състояние `fail` и всички следващи четения се провалят.
4. **Липсваща `'\0'` след `read`.** `read` чете точно толкова байта, колкото е казано, и не терминира низа.
5. **Липсва `std::ios::binary`** при двоични файлове. Под Windows `\n` се преобразува и данните се повреждат.
6. **Смесване на `>>` и `getline`** без `ignore()` — същият проблем с оставения `'\n'` като при `cin`.
7. **Грешен относителен път.** Файлът се търси спрямо работната директория на програмата, не спрямо `.cpp` файла.
8. **Неизчистени флагове.** След `fail()` трябва `clear()`, преди потокът да се използва отново.

---
