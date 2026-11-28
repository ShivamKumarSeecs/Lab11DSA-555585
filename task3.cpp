#include <iostream>
using namespace std;

// Shivam Kumar 555585
// BSCS-15-D

const int CAP = 20;

struct Job
{
    int id;
    int priority;
};

// swap whole jobs so id stays with its priority
void swapJob(Job &a, Job &b)
{
    Job temp = a;
    a = b;
    b = temp;
}

bool insertJob(Job heap[], int &size, int capacity, Job item)
{
    if (size == capacity)
        return false;

    // put the new job at the end then move it up
    heap[size] = item;
    int i = size;
    size++;

    while (i > 0 && heap[(i - 1) / 2].priority < heap[i].priority)
    {
        swapJob(heap[(i - 1) / 2], heap[i]);
        i = (i - 1) / 2;
    }
    // return true
    return true;
}

bool peekJob(const Job heap[], int size, Job &item)
{
    if (size == 0)
        return false;
    item = heap[0];
    return true;
}

bool removeJob(Job heap[], int &size, Job &item)
{
    if (size == 0)
        return false;

    // save the root, then bring the last job to the top
    item = heap[0];
    heap[0] = heap[size - 1];
    size--;

    // move it down until the heap is fixed
    int i = 0;
    while (true)
    {
        int big = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < size && heap[left].priority > heap[big].priority)
            big = left;
        if (right < size && heap[right].priority > heap[big].priority)
            big = right;
        if (big == i)
            break;
        swapJob(heap[i], heap[big]);
        i = big;
    }
    return true;
}

void displayJobs(Job heap[], int size)
{
    if (size == 0)
    {
        cout << "queue is empty" << endl;
        return;
    }
    cout << "heap order, not service order" << endl;
    for (int i = 0; i < size; i++)
        cout << "index " << i << "  id " << heap[i].id << "  priority " << heap[i].priority << endl;
}

void runTests()
{
    Job heap[CAP];
    int size = 0;
    Job item;

    cout << "---- test sequence ----" << endl;

    // empty queue checks
    if (!peekJob(heap, size, item))
        cout << "peek on empty failed as expected" << endl;
    if (!removeJob(heap, size, item))
        cout << "remove on empty failed as expected" << endl;

    Job first[4] = {{101, 3}, {102, 5}, {103, 1}, {104, 4}};
    for (int i = 0; i < 4; i++)
        insertJob(heap, size, CAP, first[i]);
    displayJobs(heap, size);

    cout << "size before peek " << size << endl;
    peekJob(heap, size, item);
    cout << "peek gave id " << item.id << " priority " << item.priority << endl;
    cout << "size after peek " << size << endl;

    removeJob(heap, size, item);
    cout << "removed id " << item.id << " priority " << item.priority << endl;

    Job extra = {105, 6};
    insertJob(heap, size, CAP, extra);

    cout << "service order" << endl;
    while (removeJob(heap, size, item))
        cout << "id " << item.id << " priority " << item.priority << endl;

    // fill the queue then try one more
    for (int i = 0; i < CAP; i++)
    {
        Job j = {200 + i, i + 1};
        insertJob(heap, size, CAP, j);
    }
    Job over = {999, 99};
    if (!insertJob(heap, size, CAP, over))
        cout << "insert into full queue failed as expected" << endl;
    cout << endl;
}

void main()
{
    runTests();

    Job heap[CAP];
    int size = 0;
    int choice = 0;

    while (choice != 5)
    {
        cout << "1 insert" << endl;
        cout << "2 peek" << endl;
        cout << "3 remove" << endl;
        cout << "4 display" << endl;
        cout << "5 exit" << endl;
        cout << "enter choice ";
        cin >> choice;

        if (choice == 1)
        {
            Job j;
            cout << "enter id and priority ";
            cin >> j.id >> j.priority;
            if (insertJob(heap, size, CAP, j))
                cout << "job added" << endl;
            else
                cout << "queue is full" << endl;
        }
        else if (choice == 2)
        {
            Job j;
            if (peekJob(heap, size, j))
                cout << "top job id " << j.id << " priority " << j.priority << endl;
            else
                cout << "queue is empty" << endl;
        }
        else if (choice == 3)
        {
            Job j;
            if (removeJob(heap, size, j))
                cout << "removed id " << j.id << " priority " << j.priority << endl;
            else
                cout << "queue is empty" << endl;
        }
        else if (choice == 4)
        {
            displayJobs(heap, size);
        }
        cout << endl;
    }
}
