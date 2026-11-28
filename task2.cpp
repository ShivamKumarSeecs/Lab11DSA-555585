#include <iostream>
using namespace std;

// Shivam Kumar 555585
// BSCS-15-D

void maxHeapify(int arr[], int n, int i)
{
    int big = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[big])
        big = left;
    if (right < n && arr[right] > arr[big])
        big = right;

    if (big != i)
    {
        int temp = arr[i];
        arr[i] = arr[big];
        arr[big] = temp;
        maxHeapify(arr, n, big);
    }
}

void buildMaxHeap(int arr[], int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
        maxHeapify(arr, n, i);
}

// bar marks the line between the heap and the sorted part
void printWithBar(int arr[], int n, int heapSize)
{
    for (int i = 0; i < n; i++)
    {
        if (i == heapSize)
            cout << "| ";
        cout << arr[i] << " ";
    }
    cout << endl;
}

void heapSort(int arr[], int n)
{
    // build the heap only one time
    buildMaxHeap(arr, n);
    cout << "after build" << endl;
    printWithBar(arr, n, n);

    for (int end = n - 1; end > 0; end--)
    {
        // biggest value goes to the end
        int temp = arr[0];
        arr[0] = arr[end];
        arr[end] = temp;

        // heap size is now end, so the sorted part is left alone
        maxHeapify(arr, end, 0);

        cout << "heap size " << end << " : ";
        printWithBar(arr, n, end);
    }
}

void testSort(const char title[], int arr[], int n)
{
    cout << "---- " << title << " ----" << endl;
    cout << "input" << endl;
    printWithBar(arr, n, n);

    heapSort(arr, n);

    cout << "final" << endl;
    printWithBar(arr, n, 0);
    cout << endl;
}

void main()
{
    int main1[7] = {35, 12, 43, 8, 51, 27, 19};
    int sorted[5] = {1, 2, 3, 4, 5};
    int reverse[5] = {9, 7, 5, 3, 1};
    int repeat[6] = {4, 2, 4, 2, 4, 2};
    int empty[1] = {0};
    int single[1] = {10};

    testSort("given array", main1, 7);
    testSort("already sorted", sorted, 5);
    testSort("reverse sorted", reverse, 5);
    testSort("repeated values", repeat, 6);
    testSort("empty array", empty, 0);
    testSort("single element", single, 1);
}
