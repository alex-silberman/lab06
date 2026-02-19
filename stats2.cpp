#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip>
#include <cstdlib>

using namespace std;

void bubbleSort(int *array, int size);
double average(int *array, int size);
double median(int* array, int size);
double stddev(int* array, int size);

int main() {
    cout << fixed << showpoint;
    cout << setprecision(2);

    ifstream ifs;
    string fname;

    cout << "Enter filename: ";
    cin >> fname;

    ifs.open(fname);
    if (!ifs.is_open()) {
        cerr << "Cannot open " << fname << endl;
        exit(1);
    }

    int x;
    int N = 0;
    while (ifs >> x) N++;

    ifs.close();

    ifs.open(fname);
    if (!ifs.is_open()) {
        cerr << "Cannot open " << fname << endl;
        exit(1);
    }

    int *grades = new int[N];
    for (int i = 0; i < N; i++) ifs >> grades[i];

    ifs.close();

    cout << "Here are some statistics:" << endl;
    cout << " N: " << N << endl;
    cout << "Average: " << average(grades, N) << endl;
    cout << "Median: " << median(grades, N) << endl;
    cout << "StdDev: " << stddev(grades, N) << endl;

    delete[] grades;
    return 0;
}

void bubbleSort(int *array, int size) {
    int temp;
    for (int i = size - 1; i >= 0; i--) {
        for (int j = 1; j <= i; j++) {
            if (array[j - 1] > array[j]) {
                temp = array[j - 1];
                array[j - 1] = array[j];
                array[j] = temp;
            }
        }
    }
}

double average(int *array, int size) {
    double sum = 0;
    for (int i = 0; i < size; i++) sum += array[i];
    return sum / size;
}

double median(int* array, int size) {
    bubbleSort(array, size);
    if (size % 2 == 1) return array[size / 2];
    return (array[size / 2 - 1] + array[size / 2]) / 2.0;
}

double stddev(int* array, int size) {
    if (size == 1) return 0.0;

    double mu = average(array, size);
    double sum = 0;
    for (int i = 0; i < size; i++) sum += pow(array[i] - mu, 2);

    return pow(sum / (size - 1), 0.5);
}