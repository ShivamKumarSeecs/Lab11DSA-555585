#include <iostream>
using namespace std;

// my name, registration number and section go here

int comps = 0;
int swaps = 0;

void printArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void bubbleSort(int arr[], int n)
{
    comps = 0;
    swaps = 0;

    for (int pass = 0; pass < n - 1; pass++)
    {
        // the unsorted part gets smaller after every pass
        for (int j = 0; j < n - 1 - pass; j++)
        {
            comps++;
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
            }
        }
        cout << "pass " << pass + 1 << " : ";
        printArray(arr, n);
    }
}

void bubbleSortOptimized(int arr[], int n)
{
    comps = 0;
    swaps = 0;

    for (int pass = 0; pass < n - 1; pass++)
    {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++)
        {
            comps++;
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
                swapped = true;
            }
        }
        cout << "pass " << pass + 1 << " : ";
        printArray(arr, n);

        // no swaps means the array is already sorted
        if (!swapped)
            break;
    }
}

void testBoth(const char title[], int original[], int n)
{
    int copy[10];

    cout << "---- " << title << " ----" << endl;

    for (int i = 0; i < n; i++)
        copy[i] = original[i];
    cout << "normal bubble sort" << endl;
    bubbleSort(copy, n);
    cout << "comparisons " << comps << "  swaps " << swaps << endl;

    for (int i = 0; i < n; i++)
        copy[i] = original[i];
    cout << "optimized bubble sort" << endl;
    bubbleSortOptimized(copy, n);
    cout << "comparisons " << comps << "  swaps " << swaps << endl;
    cout << endl;
}

void main()
{
    int a[5] = {5, 1, 4, 2, 8};
    int b[5] = {1, 2, 4, 5, 8};
    int c[5] = {8, 5, 4, 2, 1};
    int repeat[6] = {3, 1, 3, 2, 1, 2};
    int empty[1] = {0};
    int single[1] = {7};

    testBoth("random order", a, 5);
    testBoth("already sorted", b, 5);
    testBoth("reverse order", c, 5);
    testBoth("repeated values", repeat, 6);
    testBoth("empty array", empty, 0);
    testBoth("single element", single, 1);
}
