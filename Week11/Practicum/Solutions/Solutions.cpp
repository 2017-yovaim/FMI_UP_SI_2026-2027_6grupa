#include <iostream>
using namespace std;

const int MAX_WORDS = 200;
const int MAX_LEN = 100;

// Task 1
size_t myStrlen(const char* str)
{
    int len = 0;

    while (str[i] != '\0')
    {
        len++;
    }

    return len;
}

// Task 2
void myStrcpy(char* dest, const char* src)
{
    if (dest == nullptr || src == nullptr)
    {
        return;
    }

    int i = 0;
    while (src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

// Task 3
void myStrcat(char* dest, const char* src)
{
    if (dest == nullptr || src == nullptr)
    {
        return;
    }

    int i = 0;
    while (dest[i] != '\0')
    {
        i++;
    }

    int j = 0;
    while (src[j] != '\0')
    {
        dest[i] = src[j];
        i++;
        j++;
    }
    dest[i] = '\0';
}

// Task 4
int myStrcmp(const char* a, const char* b)
{
    if (a == nullptr && b == nullptr)
    {
        return 0;
    }

    if (a == nullptr)
    {
        return -1;//negative value
    }

    if (b == nullptr)
    {
        return 1;//positive value
    }

    int i = 0;
    while (a[i] != '\0' && a[i] == b[i])
    {
        i++;
    }

    return a[i] - b[i];//negative or positive value
}

// Task 5
int myAtoi(const char* str)
{
    if (str == nullptr)
    {
        return 0;
    }

    int i = 0;
    while (str[i] == ' ')
    {
        i++;
    }

    int sign = 1;
    if (str[i] == '-')
    {
        sign = -1;
        i++;
    }
    else if (str[i] == '+')
    {
        i++;
    }

    int result = 0;
    while (str[i] >= '0' && str[i] <= '9')
    {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return sign * result;
}

// Task 6
void toLower(char* str)
{
    if (str == nullptr)
    {
        return;
    }

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'A' && str[i] <= 'Z')
        {
            str[i] = str[i] + ('a' - 'A');
        }
    }
}

void toUpper(char* str)
{
    if (str == nullptr)
    {
        return;
    }

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'a' && str[i] <= 'z')
        {
            str[i] = str[i] - ('a' - 'A');
        }
    }
}

// Task 7: 
void insertSymbol(const char* text, char* result, char symbol, size_t i)
{
    if (text == nullptr || result == nullptr)
    {
        return;
    }

    int length = myStrlen(text);
    int index = i;
    if (index > length)
    {
        index = length;
    }

    int pos = 0;
    for (int k = 0; k < index; k++)
    {
        result[pos] = text[k];
        pos++;
    }

    result[pos] = symbol;
    pos++;

    for (int k = index; k < length; k++)
    {
        result[pos] = text[k];
        pos++;
    }
    result[pos] = '\0';
}

// Task 8
void countDigits(const char* digits, char* result)
{
    if (digits == nullptr || result == nullptr)
    {
        return;
    }

    int count[10] = {0};//there are 10 digits -> [0,9]

    for (int i = 0; digits[i] != '\0'; i++)
    {
        if (digits[i] >= '0' && digits[i] <= '9')
        {
            count[digits[i] - '0']++;
        }
    }

    int pos = 0;
    for (int d = 0; d < 10; d++)
    {
        if (count[d] == 0)
        {
            continue;
        }

        if (pos > 0)
        {
            result[pos] = ' ';
            pos++;
        }

        result[pos] = '0' + d;
        pos++;
        result[pos] = ':';
        pos++;

        char tmp[12];
        int len = 0;
        int c = count[d];
        while (c > 0)
        {
            tmp[len] = '0' + c % 10;
            len++;
            c = c / 10;
        }

        while (len > 0)
        {
            len--;
            result[pos] = tmp[len];
            pos++;
        }
    }
    result[pos] = '\0';
}

// Task 9
void removeSymbol(char* text, char symbol)
{
    if (text == nullptr)
    {
        return;
    }

    int write = 0;//use pointers write and read
    for (int read = 0; text[read] != '\0'; read++)
    {
        if (text[read] != symbol)
        {
            text[write] = text[read];
            write++;
        }
    }
    text[write] = '\0';
}

// Task 10
void capitalizeWords(char* text)
{
    if (text == nullptr)
    {
        return;
    }

    for (int i = 0; text[i] != '\0'; i++)
    {
        bool startOfWord = (i == 0 || text[i - 1] == ' ');

        if (startOfWord && text[i] >= 'a' && text[i] <= 'z')
        {
            text[i] = text[i] - ('a' - 'A');
        }
    }
}

// Returns true if text starting at position pos begins with pattern
bool matchesAt(const char* text, int pos, const char* pattern)
{
    int j = 0;
    while (pattern[j] != '\0')
    {
        if (text[pos + j] != pattern[j])
        {
            return false;
        }
        j++;
    }
    return true;
}

// Task 11
int countOccurrences(const char* text, const char* pattern)
{
    if (text == nullptr || pattern == nullptr)
    {
        return 0;
    }

    int patLen = myStrlen(pattern);
    if (patLen == 0)
    {
        return 0;
    }

    int count = 0;
    int i = 0;
    while (text[i] != '\0')
    {
        if (matchesAt(text, i, pattern))
        {
            count++;
            i += patLen;
        }
        else
        {
            i++;
        }
    }
    return count;
}

// Task 12
void replaceAll(char* text, const char* pattern, const char* replacement)
{
    if (text == nullptr || pattern == nullptr || replacement == nullptr)
    {
        return;
    }

    int patLen = myStrlen(pattern);
    if (patLen == 0)
    {
        return;
    }

    char temp[2001];
    int pos = 0;
    int i = 0;
    while (text[i] != '\0')
    {
        if (matchesAt(text, i, pattern))
        {
            for (int k = 0; replacement[k] != '\0'; k++)
            {
                temp[pos] = replacement[k];
                pos++;
            }
            i += patLen;
        }
        else
        {
            temp[pos] = text[i];
            pos++;
            i++;
        }
    }
    temp[pos] = '\0';

    myStrcpy(text, temp);
}

// Words are separated by spaces and tabs 
bool isDelimiter(char c)
{
    return (c == ' ' || c == '\t' || c == '\n');
}

// Task 13
int countWords(const char* text)
{
    if (text == nullptr)
    {
        return 0;
    }

    int count = 0;
    bool inWord = false;
    for (int i = 0; text[i] != '\0'; i++)
    {
        if (isDelimiter(text[i]))
        {
            inWord = false;
        }
        else if (!inWord)
        {
            inWord = true;
            count++;
        }
    }
    return count;
}

// Splits text into words and stores them in words. Returns the number of words.
int splitWords(const char* text, char words[][MAX_LEN])
{
    int wordCount = 0;
    int len = 0;
    for (int i = 0; ; i++)
    {
        if (text[i] != '\0' && !isDelimiter(text[i]))
        {
            if (len < MAX_LEN - 1)
            {
                words[wordCount][len] = text[i];
                len++;
            }
        }
        else
        {
            if (len > 0)
            {
                words[wordCount][len] = '\0';
                wordCount++;
                len = 0;
            }
            if (text[i] == '\0' || wordCount == MAX_WORDS)
            {
                break;
            }
        }
    }
    return wordCount;
}

// Task 14
void mostFrequentWord(const char* text, char* result)
{
    if (result == nullptr)
    {
        return;
    }
    if (text == nullptr)
    {
        result[0] = '\0';
        return;
    }

    char words[MAX_WORDS][MAX_LEN];
    int wordCount = splitWords(text, words);

    for (int i = 0; i < wordCount; i++)
    {
        toLower(words[i]);
    }

    int bestIndex = -1;
    int bestCount = 0;
    for (int i = 0; i < wordCount; i++)
    {
        int count = 0;
        for (int j = 0; j < wordCount; j++)
        {
            if (myStrcmp(words[i], words[j]) == 0)
            {
                count++;
            }
        }

        if (count > bestCount)
        {
            bestCount = count;
            bestIndex = i;
        }
    }

    if (bestIndex == -1)
    {
        result[0] = '\0';
    }
    else
    {
        myStrcpy(result, words[bestIndex]);
    }
}

// Task 15
void smallestWord(const char* text, char* result)
{
    if (result == nullptr)
    {
        return;
    }
    if (text == nullptr)
    {
        result[0] = '\0';
        return;
    }

    char words[MAX_WORDS][MAX_LEN];
    int wordCount = splitWords(text, words);

    if (wordCount == 0)
    {
        result[0] = '\0';
        return;
    }

    int best = 0;
    for (int i = 1; i < wordCount; i++)
    {
        char a[MAX_LEN];
        char b[MAX_LEN];
        myStrcpy(a, words[i]);
        myStrcpy(b, words[best]);
        toLower(a);
        toLower(b);

        if (myStrcmp(a, b) < 0)
        {
            best = i;
        }
    }
    myStrcpy(result, words[best]);
}

int main()
{
    return 0;
}
