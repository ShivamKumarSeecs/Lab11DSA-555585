#include <iostream>
using namespace std;

// Shivam Kuamr 555585
// BSCS-15-D

int comps = 0;
int swaps = 0;
bool show = true;

void printArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void selectionSort(int arr[], int n)
{
    comps = 0;
    swaps = 0;

    for (int i = 0; i < n - 1; i++)
    {
        int minIndex = i;
        for (int j = i + 1; j < n; j++)
        {
            comps++;
            if (arr[j] < arr[minIndex])
                minIndex = j;
        }

        // swap only when the minimum is somewhere else
        if (minIndex != i)
        {
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
            swaps++;
        }
        if (show)
        {
            cout << "pass " << i + 1 << " : ";
            printArray(arr, n);
        }
    }
}

// bubble sort copies are here so this file runs alone
void bubbleSort(int arr[], int n)
{
    comps = 0;
    swaps = 0;
    for (int pass = 0; pass < n - 1; pass++)
    {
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
        if (!swapped)
            break;
    }
}

void testSelection(const char title[], int original[], int n)
{
    int copy[10];
    cout << "---- " << title << " ----" << endl;
    for (int i = 0; i < n; i++)
        copy[i] = original[i];

    show = true;
    selectionSort(copy, n);
    cout << "comparisons " << comps << "  swaps " << swaps << endl;
    cout << endl;
}

void compareAll(const char title[], int original[], int n)
{
    int copy[10];
    show = false;

    cout << title << endl;

    for (int i = 0; i < n; i++)
        copy[i] = original[i];
    bubbleSort(copy, n);
    cout << "  bubble     comparisons " << comps << "  swaps " << swaps << endl;

    for (int i = 0; i < n; i++)
        copy[i] = original[i];
    bubbleSortOptimized(copy, n);
    cout << "  optimized  comparisons " << comps << "  swaps " << swaps << endl;

    for (int i = 0; i < n; i++)
        copy[i] = original[i];
    selectionSort(copy, n);
    cout << "  selection  comparisons " << comps << "  swaps " << swaps << endl;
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

    testSelection("random order", a, 5);
    testSelection("already sorted", b, 5);
    testSelection("reverse order", c, 5);
    testSelection("repeated values", repeat, 6);
    testSelection("empty array", empty, 0);
    testSelection("single element", single, 1);

    cout << "==== comparison of all three ====" << endl;
    compareAll("random order", a, 5);
    compareAll("already sorted", b, 5);
    compareAll("reverse order", c, 5);
}
