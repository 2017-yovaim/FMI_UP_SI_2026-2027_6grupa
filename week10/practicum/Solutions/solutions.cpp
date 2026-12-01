#include <iostream>
using namespace std;


// Указатели и адресна аритметика

// Задача 1
void swapPointers(int*& a, int*& b)
{
    int* temp = a;
    a = b;
    b = temp;
}

// Задача 2
void swapValues(int* a, int* b)
{
    if (a == nullptr || b == nullptr) return;

    int temp = *a;
    *a = *b;
    *b = temp;
}

// Задача 3

void printAtIndex(const int* arr, size_t size, size_t index)
{
    if (arr == nullptr || index >= size)
    {
        cout << "Invalid index" << endl;
        return;
    }
    cout << *(arr + index) << endl;
}

// Задача 4
void minMax(const int* arr, size_t size, int* min, int* max)
{
    if (arr == nullptr || size == 0 || min == nullptr || max == nullptr) return;

    *min = *arr;
    *max = *arr;

    const int* end = arr + size;
    for (const int* p = arr + 1; p < end; ++p)
    {
        if (*p < *min) *min = *p;
        if (*p > *max) *max = *p;
    }
}

// Задача 5
ptrdiff_t distanceBetween(const int* arr, size_t size, int value)
{
    if (arr == nullptr) return -1;

    const int* first = nullptr;
    const int* last = nullptr;
    const int* end = arr + size;

    for (const int* p = arr; p < end; ++p)
    {
        if (*p == value)
        {
            if (first == nullptr)
            {
                first = p;
            }
            last = p;
        }
    }

    if (first == nullptr) return -1;

    return last - first; // изваждането на указатели дава брой елементи
}

// Задача 6
void copyArray(const int* src, int* dest, size_t n)
{
    if (src == nullptr || dest == nullptr) return;

    const int* end = src + n;
    while (src < end)
    {
        *dest = *src;
        ++src;
        ++dest;
    }
}

// Задача 7
bool areEqual(const int* a, size_t sizeA, const int* b, size_t sizeB)
{
    if (sizeA != sizeB) return false;
    if (sizeA == 0) return true;
    if (a == nullptr || b == nullptr) return false;

    const int* endA = a + sizeA;
    while (a < endA)
    {
        if (*a != *b) return false;
        ++a;
        ++b;
    }
    return true;
}

// Задача 8
// Два указателя: четящ (read) и пишещ (write).
void moveZerosToEnd(int* arr, size_t size)
{
    if (arr == nullptr) return;

    int* end = arr + size;
    int* write = arr;

    for (int* read = arr; read < end; ++read)
    {
        if (*read != 0)
        {
            *write = *read;
            ++write;
        }
    }

    while (write < end)
    {
        *write = 0;
        ++write;
    }
}

// Задача 9
// Матрицата е последователна в паметта: [i][j] -> matrix + i * n + j
void printMainDiagonal(const int* matrix, size_t n)
{
    if (matrix == nullptr) return;

    for (size_t i = 0; i < n; ++i)
    {
        cout << *(matrix + i * n + i) << " ";
    }
    cout << endl;
}


// Динамична памет

// Помощни функции
void freeMatrix(int** matrix, size_t rows)
{
    if (matrix == nullptr) return;

    for (size_t i = 0; i < rows; ++i)
    {
        delete[] matrix[i];
        matrix[i] = nullptr;
    }
    delete[] matrix;
    matrix = nullptr;
}

void printMatrix(const int* const* matrix, size_t rows, size_t cols)
{
    for (size_t i = 0; i < rows; ++i)
    {
        for (size_t j = 0; j < cols; ++j)
        {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
}

// Задача 1
// Връща динамичен масив с n елемента (инициализирани с 0).
// Извикващият трябва да извика delete[].
int* createArray(size_t n)
{
    return new int[n]();
}

// Задача 2
// Връща динамична матрица n x m (инициализирана с 0).
// Извикващият трябва да извика freeMatrix.
int** createMatrix(size_t n, size_t m)
{
    int** matrix = new int*[n];
    for (size_t i = 0; i < n; ++i)
    {
        matrix[i] = new int[m]();
    }
    return matrix;
}

// Задача 3
int** transpose(const int* const* matrix, size_t rows, size_t cols)
{
    int** result = createMatrix(cols, rows);

    for (size_t i = 0; i < rows; ++i)
    {
        for (size_t j = 0; j < cols; ++j)
        {
            result[j][i] = matrix[i][j];
        }
    }
    return result;
}

// Задача 4
// Произведение на A (n x m) и B (m x p) -> нова матрица n x p.
int** multiply(const int* const* a, size_t n, size_t m, const int* const* b, size_t p)
{
    int** result = createMatrix(n, p);

    for (size_t i = 0; i < n; ++i)
    {
        for (size_t j = 0; j < p; ++j)
        {
            int sum = 0;
            for (size_t k = 0; k < m; ++k)
            {
                sum += a[i][k] * b[k][j];
            }
            result[i][j] = sum;
        }
    }
    return result;
}

// Задача 6
int* divisibleBy(const int* a, size_t sizeA, const int* b, size_t sizeB, size_t& k)
{
    if (k == 0) // деление на нула
    {
        return nullptr;
    }

    size_t divisor = k;
    size_t count = 0;

    for (size_t i = 0; i < sizeA; ++i)
    {
        if (a[i] % (int)divisor == 0) 
        {
            ++count;
        }
    }

    for (size_t i = 0; i < sizeB; ++i)
    {
        if (b[i] % (int)divisor == 0) ++count;
    }

    int* result = new int[count];
    size_t idx = 0;

    for (size_t i = 0; i < sizeA; ++i)
    {
        if (a[i] % (int)divisor == 0) result[idx++] = a[i];
    }
    for (size_t i = 0; i < sizeB; ++i)
    {
        if (b[i] % (int)divisor == 0) result[idx++] = b[i];
    }

    k = count; 
    return result;
}

// Задача 7
void removeRowAndCol(int**& matrix, size_t& rows, size_t& cols, size_t r, size_t c)
{
    if (matrix == nullptr || r >= rows || c >= cols) return;

    int** result = createMatrix(rows - 1, cols - 1);

    size_t ri = 0;
    for (size_t i = 0; i < rows; ++i)
    {
        if (i == r) continue;

        size_t cj = 0;
        for (size_t j = 0; j < cols; ++j)
        {
            if (j == c) continue;
            result[ri][cj] = matrix[i][j];
            ++cj;
        }
        ++ri;
    }

    freeMatrix(matrix, rows);
    matrix = result;
    --rows;
    --cols;
}

// Задача 8
void fillRowsAndCols(bool** matrix, size_t rows, size_t cols)
{
    if (matrix == nullptr) return;

    bool* rowHasOne = new bool[rows]();
    bool* colHasOne = new bool[cols]();

    for (size_t i = 0; i < rows; ++i)
    {
        for (size_t j = 0; j < cols; ++j)
        {
            if (matrix[i][j])
            {
                rowHasOne[i] = true;
                colHasOne[j] = true;
            }
        }
    }

    for (size_t i = 0; i < rows; ++i)
    {
        for (size_t j = 0; j < cols; ++j)
        {
            if (rowHasOne[i] || colHasOne[j])
            {
                matrix[i][j] = true;
            }
        }
    }

    delete[] rowHasOne;
    rowHasOne = nullptr;
    delete[] colHasOne;
    colHasOne = nullptr;
}

//Задача 9
int* resize(int* arr, int currentCapacity, int newCapacity) 
{
    if (newCapacity <= 0) 
    {
        delete[] arr;
        аrr = nullptr;
        return nullptr;
    }

    int* newArr = new int[newCapacity];

    int limit = (newCapacity < currentCapacity) ? newCapacity : currentCapacity;
    for (int i = 0; i < limit; ++i) 
    {
        newArr[i] = arr[i];
    }

    delete[] arr;
    arr = nullptr;

    return newArr;
}

int main()
{
    return 0;
}
