#include <iostream>
#include <iomanip>
#include <Windows.h>

using namespace std;
const int sizeOfMatrix = 8;
const int blockSize = sizeOfMatrix / 2;
int const matrixMax = sizeOfMatrix * sizeOfMatrix;
int const matrixMin = 0;

void clear() {
    system("cls");
}

void getMatrix(int* matrix) {
    int* index = matrix;
    for (int i = 0; i < sizeOfMatrix; ++i) {
        for (int j = 0; j < sizeOfMatrix; ++j, index++) {
            *index = matrixMin + (rand() % (matrixMax - matrixMin + 1));
        }
    }
}

void printMatrix(int* matrix) {
    for (int i = 0; i < sizeOfMatrix; ++i) {
        for (int j = 0; j < sizeOfMatrix; ++j) {
            cout << setw(4) << matrix[i * sizeOfMatrix + j];

        }
        cout << '\n';

    }
}

void printMatrixBorders(int* matrix) {
    for (int i = 0; i < sizeOfMatrix; ++i) {
        for (int j = 0; j < sizeOfMatrix; ++j) {
            cout << setw(4) << matrix[i * sizeOfMatrix + j];
            if (j == (sizeOfMatrix / 2 - 1)) {
                cout << ' ';
            }
        }
        cout << '\n';
        cout << '\n';
        if (i == (sizeOfMatrix / 2 - 1)) {
            cout << '\n';
        }

    }
}

/*=======1 задание*/
void printSpiralConsole(const int* matrix, int size) {
    HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD destCoord;

    const int* base = matrix;

    int top = 0;
    int bottom = size - 1;
    int left = 0;
    int right = size - 1;

    while (top <= bottom && left <= right) {
        const int* ptr = base + top * size + left;

        for (int j = left; j <= right; ++j) {
            destCoord.X = j * 4;
            destCoord.Y = top;
            SetConsoleCursorPosition(hStdout, destCoord);
            cout << *ptr++;
            cout.flush();
            Sleep(100);
        }
        top++;

        ptr = base + top * size + right;
        for (int i = top; i <= bottom; ++i) {
            destCoord.X = right * 4;
            destCoord.Y = i;
            SetConsoleCursorPosition(hStdout, destCoord);
            cout << *ptr++;
            cout.flush();
            Sleep(100);
        } right--;

        ptr = base + bottom * size + right;
        for (int j = right; j >= left; --j) {
            destCoord.X = j * 4;
            destCoord.Y = bottom;
            SetConsoleCursorPosition(hStdout, destCoord);
            cout << *ptr--;
            cout.flush();
            Sleep(100);
        } bottom--;

        ptr = base + bottom * size + left;
        for (int i = bottom; i >= top; --i) {
            destCoord.X = left * 4;
            destCoord.Y = i;
            SetConsoleCursorPosition(hStdout, destCoord);
            cout << *ptr;
            cout.flush();
            ptr -= size;
            Sleep(100);
        }
        left++;
    }



}

void printSnakeConsole(const int* matrix, int size) {
    HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD destCoord;

    const int* base = matrix;

    int top = 0;
    int bottom = size - 1;
    int left = 0;
    int right = size - 1;

    while (left + 1 < size) {
        const int* ptr = base + top * size + left;

        for (int i = top; i <= bottom; ++i) {
            destCoord.X = left * 4;
            destCoord.Y = i;
            SetConsoleCursorPosition(hStdout, destCoord);
            cout << *ptr;
            cout.flush();
            ptr += size;
            Sleep(100);
        }
        left++;


        ptr = base + bottom * size + left;
        for (int i = bottom; i >= top; --i) {
            destCoord.X = left * 4;
            destCoord.Y = i;
            SetConsoleCursorPosition(hStdout, destCoord);
            cout << *ptr;
            cout.flush();
            ptr -= size;
            Sleep(100);
        }
        left++;

    }
}

/*=============2 задание */

void clockwiseMatrix(int* matrix, int size) {

    int half = size / 2;

    for (int i = 0; i < half; i++) {
        for (int j = 0; j < half; j++) {

            int* A = matrix + i * size + j;
            int* B = matrix + i * size + (j + half);
            int* C = matrix + (i + half) * size + j;
            int* D = matrix + (i + half) * size + (j + half);

            int temp = *D;

            *D = *B;
            *B = *A;
            *A = *C;
            *C = temp;
        }
    }
}

void crossMatrix(int* matrix, int size) {

    int half = size / 2;

    for (int i = 0; i < half; i++) {
        for (int j = 0; j < half; j++) {

            int* A = matrix + i * size + j;
            int* B = matrix + i * size + (j + half);
            int* C = matrix + (i + half) * size + j;
            int* D = matrix + (i + half) * size + (j + half);

            int temp1 = *D;
            int temp2 = *B;

            *D = *A;
            *A = temp1;
            *B = *C;
            *C = temp2;
        }
    }
}

void upDownMatrix(int* matrix, int size) {

    int half = size / 2;

    for (int i = 0; i < half; i++) {
        for (int j = 0; j < half; j++) {

            int* A = matrix + i * size + j;
            int* B = matrix + i * size + (j + half);
            int* C = matrix + (i + half) * size + j;
            int* D = matrix + (i + half) * size + (j + half);

            int temp1 = *D;
            int temp2 = *C;

            *D = *B;
            *B = temp1;

            *C = *A;
            *A = temp2;
        }
    }
}

void sideToSideMatrix(int* matrix, int size) {

    int half = size / 2;

    for (int i = 0; i < half; i++) {
        for (int j = 0; j < half; j++) {

            int* A = matrix + i * size + j;
            int* B = matrix + i * size + (j + half);
            int* C = matrix + (i + half) * size + j;
            int* D = matrix + (i + half) * size + (j + half);

            int temp1 = *D;
            int temp2 = *B;

            *D = *C;
            *C = temp1;

            *B = *A;
            *A = temp2;
        }
    }
}
/*===============3 задание */
void insertionSort(int* matrix) {
    for (int i = 1; i < sizeOfMatrix * sizeOfMatrix; ++i) {
        int* matrixPtr = matrix;
        int key = *(matrixPtr + i);
        int j = i - 1;

        while (j >= 0 && *(matrixPtr + j) > key) {
            *(matrixPtr + j + 1) = *(matrixPtr + j);
            --j;
        }
        *(matrixPtr + j + 1) = key;
    }
}


void combSort(int* matrix) {
    const double shrink = 1.247;  // Оптимальный коэффициент уменьшения

    int size = sizeOfMatrix * sizeOfMatrix;
    int gap = size;
    bool swapped = true;

    while (gap > 1 || swapped) {
        gap = static_cast<int>(gap / shrink);
        if (gap < 1) gap = 1;

        swapped = false;
        for (int* matrixPtr = matrix; matrixPtr + gap < matrix + size; ++matrixPtr) {
            if (*matrixPtr > *(matrixPtr + gap)) {
                swap(*matrixPtr, *(matrixPtr + gap));
                swapped = true;
            }
        }
    }
}

void operations(int* matrix, int size, int operationType, int operationNumber) {

    switch (operationType) {
    case 1:
        // сложение
        for (int* ptr = matrix; ptr < matrix + size * size; ++ptr) {
            *ptr += operationNumber;
        }
        break;

    case 2:
        // вычитание
        for (int* ptr = matrix; ptr < matrix + size * size; ++ptr) {
            *ptr -= operationNumber;
        }
        break;

    case 3:
        // умножение
        for (int* ptr = matrix; ptr < matrix + size * size; ++ptr) {
            *ptr = *ptr * operationNumber;
        }
        break;

    case 4:
        // деление
        for (int* ptr = matrix; ptr < matrix + size * size; ++ptr) {
            *ptr /= operationNumber;
        }
        break;


    }
}

/* =========================== ИДЗ */

void subtractMatricesWithSteps(int* matrix, int size) {
    int matrixA[sizeOfMatrix * sizeOfMatrix];
    int matrixB[sizeOfMatrix * sizeOfMatrix];

    getMatrix(matrixA);
    getMatrix(matrixB);

    clear();
    cout << "Шаг 1: Первая матрица (A):" << endl;
    printMatrix(matrixA);
    cout << endl;

    int exit5;
    cout << "\n1. Следующий шаг\n";
    cin >> exit5;



    cout << "\nШаг 2: Вторая матрица (B):" << endl;
    printMatrix(matrixB);
    cout << endl;

    cout << "\n1. Следующий шаг\n";
    cin >> exit5;


    int* ptrA = matrixA;
    int* ptrB = matrixB;
    int k = 1;
    cout << "\nШаг 3: Процесс вычитания B - A:" << endl;
    for (int* ptr = matrix; ptr < matrix + size * size; ++ptr) {
        *ptr = *ptrB - *ptrA;
        cout << k << ": " << *ptrB << " - " << *ptrA << " = " << *ptr << "\n";
        ++ptrB;
        ++ptrA;
        ++k;
    }
}

bool matrixCreated;
int main()
{

    setlocale(LC_ALL, "");
    int matrix[sizeOfMatrix * sizeOfMatrix];

    int cursor;
    while (true) {
        cout << "\n\n\n\n\n\n\n\n\n\n\nПрактическая работа №3. Ермаков Дмитрий\n";
        cout << "1. Задание 1\n";
        cout << "2. Задание 2\n";
        cout << "3. Задание 3\n";
        cout << "4. Задание 4\n";
        cout << "5. ИДЗ №5\n";
        cout << "0. Выход\n";
        cout << "Введите номер: ";

        cin >> cursor;
        switch (cursor) {
        case 1:

            getMatrix(matrix);
            int cursor1;
            cout << "\nВид вывода:   1. Спираль    2. Змейка    3. Моментально\n" << endl;
            cin >> cursor1;
            clear();
            switch (cursor1) {
            case 1:
                printSpiralConsole(matrix, sizeOfMatrix);
                break;
            case 2:
                printSnakeConsole(matrix, sizeOfMatrix);
                break;
            case 3:
                printMatrix(matrix);
                break;
            default:
                cout << "Нет такого!!!!!!!!!!!!!!!!!!!!!!";
                break;
            }
            cout << "\n\n\n\n\n\n\n0. Выход\n";

            matrixCreated = true;
            int exit;
            cin >> exit;
            clear();
            break;
        case 2:
            if (matrixCreated == false) {
                cout << "\nМатрица не создана.\n0. Выход\n";
                cin >> exit;
                clear();
                break;
            }
            clear();
            int number2;
            cout << "Исходная матрица:\n\n";
            printMatrixBorders(matrix);
            clockwiseMatrix(matrix, sizeOfMatrix);
            cout << "Смещение по часовой:\n\n";
            printMatrixBorders(matrix);
            cout << "\n1. Следующий шаг\n";
            cin >> number2;
            clear();

            cout << "Исходная матрица:\n\n";
            printMatrixBorders(matrix);
            crossMatrix(matrix, sizeOfMatrix);
            cout << "Смещение крест-накрест:\n\n";
            printMatrixBorders(matrix);
            cout << "\n1. Следующий шаг\n";
            cin >> number2;
            clear();

            cout << "Исходная матрица:\n\n";
            printMatrixBorders(matrix);
            upDownMatrix(matrix, sizeOfMatrix);
            cout << "Отражение блоков по горизонтали:\n\n";
            printMatrixBorders(matrix);
            cout << "\n1. Следующий шаг\n";
            cin >> number2;
            clear();

            cout << "Исходная матрица:\n\n";
            printMatrixBorders(matrix);
            sideToSideMatrix(matrix, sizeOfMatrix);
            cout << "Отражение блоков по вертикали:\n\n";
            printMatrixBorders(matrix);
            cout << "\n0. Выход\n";


            int exit2;
            cin >> exit2;
            clear();
            break;
        case 3:
            clear();
            cout << "Исходная матрица:\n\n";
            printMatrixBorders(matrix);
            insertionSort(matrix);
            cout << "Матрица после сортировки:\n\n";
            printMatrixBorders(matrix);
            cout << "\n0. Выход\n";


            int exit3;
            cin >> exit3;
            clear();
            break;
        case 4:
            clear();
            cout << "Исходная матрица:\n\n";
            printMatrixBorders(matrix);
            cout << "\nВыберите операцию: 1 - сложение, 2 - вычитание, 3 - умножение, 4 - деление\n";
            int operationType;
            cin >> operationType;
            cout << "\nВведите число:\n";

            int operationNumber;
            cin >> operationNumber;

            if (operationNumber == 0 && operationType == 4) {
                clear();
                cout << "Не получается :(";
                cout << "\n0. Выход\n";


                int exit4;
                cin >> exit4;
                clear();
                break;
            }
            operations(matrix, sizeOfMatrix, operationType, operationNumber);
            cout << "\nМатрица после проведения математических операций:\n\n";
            printMatrixBorders(matrix);
            cout << "\n0. Выход\n";


            int exit4;
            cin >> exit4;
            clear();
            break;
        case 5:
            int matrixResult[sizeOfMatrix * sizeOfMatrix];
            subtractMatricesWithSteps(matrixResult, sizeOfMatrix);
            cout << "\n";
            cout << "Получившаяся матрица:\n";
            printMatrix(matrixResult);
            cout << "\n0. Выход\n";
            int exit5;
            cin >> exit5;
            clear();
            break;




        }
    }
    return 0;
}