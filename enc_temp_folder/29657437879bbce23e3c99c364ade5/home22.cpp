// home22.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>
using namespace std;

void printMatrix(int** matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
}

int** addRowToEnd(int** matrix, int& rows, int cols, int* newRow) {
    int** newMatrix = new int* [rows + 1];

    for (int i = 0; i < rows; i++) {
        newMatrix[i] = matrix[i];
    }

    newMatrix[rows] = new int[cols];
    for (int j = 0; j < cols; j++) {
        newMatrix[rows][j] = newRow[j];
    }

    rows++;
    return newMatrix;
}

int** addRowToStart(int** matrix, int& rows, int cols, int* newRow) {
    int** newMatrix = new int* [rows + 1];

    newMatrix[0] = new int[cols];
    for (int j = 0; j < cols; j++) {
        newMatrix[0][j] = newRow[j];
    }

    for (int i = 0; i < rows; i++) {
        newMatrix[i + 1] = matrix[i];
    }

    rows++;
    return newMatrix;
}

int** addRowAtPosition(int** matrix, int& rows, int cols, int* newRow, int pos) {
    int** newMatrix = new int* [rows + 1];

    for (int i = 0; i < pos; i++) {
        newMatrix[i] = matrix[i];
    }

    newMatrix[pos] = new int[cols];
    for (int j = 0; j < cols; j++) {
        newMatrix[pos][j] = newRow[j];
    }

    for (int i = pos; i < rows; i++) {
        newMatrix[i + 1] = matrix[i];
    }

    rows++;
    return newMatrix;
}

int** removeRowsWithZeros(int** matrix, int& rows, int cols) {
    int count = 0;

    for (int i = 0; i < rows; i++) {
        bool hasZero = false;
        for (int j = 0; j < cols; j++) {
            if (matrix[i][j] == 0) {
                hasZero = true;
                break;
            }
        }
        if (!hasZero) count++;
    }

    if (count == 0) return nullptr;

    int** newMatrix = new int* [count];
    int index = 0;

    for (int i = 0; i < rows; i++) {
        bool hasZero = false;
        for (int j = 0; j < cols; j++) {
            if (matrix[i][j] == 0) {
                hasZero = true;
                break;
            }
        }
        if (!hasZero) {
            newMatrix[index] = matrix[i];
            index++;
        }
    }

    rows = count;
    return newMatrix;
}

int** sumMatrices(int** m1, int** m2, int rows, int cols) {
    int** result = new int* [rows];
    for (int i = 0; i < rows; i++) {
        result[i] = new int[cols];
        for (int j = 0; j < cols; j++) {
            result[i][j] = m1[i][j] + m2[i][j];
        }
    }
    return result;
}

// Завдання 6: Множення матриць
int** multiplyMatrices(int** A, int rA, int cA, int** B, int rB, int cB) {
    if (cA != rB) return nullptr;

    int** result = new int* [rA];
    for (int i = 0; i < rA; i++) {
        result[i] = new int[cB];
        for (int j = 0; j < cB; j++) {
            result[i][j] = 0;
            for (int k = 0; k < cA; k++) {
                result[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return result;
}

int** convertTo2D(int* arr, int size, int rows, int cols) {
    if (rows * cols != size) return nullptr;

    int** matrix = new int* [rows];
    int index = 0;

    for (int i = 0; i < rows; i++) {
        matrix[i] = new int[cols];
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = arr[index++];
        }
    }
    return matrix;
}

void findLongestSurname() {
    string surnames[5];
    string longest;
    int maxLen = 0;

    cout << "Введіть 5 прізвищ:" << endl;
    for (int i = 0; i < 5; i++) {
        cin >> surnames[i];
        if (surnames[i].length() > maxLen) {
            maxLen = surnames[i].length();
            longest = surnames[i];
        }
    }

    cout << "Найдовше: " << longest << " (" << maxLen << " літер)" << endl;
}

int** createMatrix(int rows, int cols) {
    int** matrix = new int* [rows];
    for (int i = 0; i < rows; i++) {
        matrix[i] = new int[cols];
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand() % 10;
        }
    }
    return matrix;
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    int rows = 2, cols = 2;
    int** matrix = createMatrix(rows, cols);

    cout << "Початкова матриця:" << endl;
    printMatrix(matrix, rows, cols);

    //1
    int newRow[] = { 7, 8 };
    matrix = addRowToEnd(matrix, rows, cols, newRow);
    cout << "Після додавання в кінець:" << endl;
    printMatrix(matrix, rows, cols);
    //2
    int newRow2[] = { 3, 0 };
    matrix = addRowToStart(matrix, rows, cols, newRow2);
    cout << "Після додавання в початок:" << endl;
    printMatrix(matrix, rows, cols);
    //3
    int newRow3[] = { 4, 5 }; 
    matrix = addRowAtPosition(matrix, rows, cols, newRow3, 2);
    cout << "Після додавання рядка в позицію 2:" << endl;
    printMatrix(matrix, rows, cols);
    //4
    matrix = removeRowsWithZeros(matrix, rows, cols);
    cout << "Після видалення рядків з нулями:" << endl;
    printMatrix(matrix, rows, cols);
    //5
    int** m1 = createMatrix(2, 2);
    int** m2 = createMatrix(2, 2);
    int** sum = sumMatrices(m1, m2, 2, 2);
    cout << "Матриця 1:" << endl;
    printMatrix(m1, 2, 2);
    cout << "Матриця 2:" << endl;
    printMatrix(m2, 2, 2);
    cout << "Сума:" << endl;
    printMatrix(sum, 2, 2);
    // Тест 6: Множення матриць
    int** m3 = createMatrix(2, 3);
    int** m4 = createMatrix(3, 2);

    if (m3 != nullptr && m4 != nullptr) {
        int** mult = multiplyMatrices(m3, 2, 3, m4, 3, 2);
        if (mult != nullptr) {
            cout << "Результат множення:" << endl;
            printMatrix(mult, 2, 2);
        }
    }
    //7
    int arr[] = { 1, 2, 3, 4, 5, 6 };
    int** converted = convertTo2D(arr, 6, 2, 3);
    cout << "Перетворений масив:" << endl;
    printMatrix(converted, 2, 3);
    //8
    findLongestSurname();

}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
