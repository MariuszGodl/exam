#include <iostream>
#include "LinkedList.h"


bool isFirstStrictlyBigger(LinkedList first, LinkedList second)
{
    if (first.length > second.length)
    {
        return true;
    }
    if (first.length < second.length)
    {
        return false;
    }
    Node * temp1 = first.head;
    Node * temp2 = second.head;
    int i = 0;
    while(i < first.length)
    {
        if (temp1->key > temp2->key)
        {
            return true;
        }
        else if (temp1->key < temp2->key)
        {
            return false;
        }
        temp1 = temp1->next;
        temp2 = temp2->next;
        i++;
    }
    return false;

}
void printArray(int size, LinkedList array[])
{
    for (int i = 0; i < size; i++)
    {
        array[i].print();
        std::cout << std::endl;
    }
}
int partition(LinkedList arr[], int start, int end)
{
   LinkedList pivot = arr[end];
   int s = start - 1;
   for (int i = start; i < end; i++)
   {
       if(isFirstStrictlyBigger(pivot, arr[i]))
       {
           s = s + 1;
           std::swap(arr[s], arr[i]);
       }
   }
   std::swap(arr[s+1], arr[end]);
   return s+1;
}

void quickSort(LinkedList arr[], int start, int end)
{
    if (start >= end)
    {
        return;
    }
    int q = partition(arr, start, end);
    quickSort(arr, start, q - 1);
    quickSort(arr, q + 1, end);
}
void createArray(int size, LinkedList array[])
{
    char choice;
    std::cin.ignore();
    for (int i = 0; i < size; i++)
    {
        choice = std::cin.get();
        while (choice != EOF && choice != '\n')
        {
            array[i].push(choice);
            choice = std::cin.get();
        }
    }
}
int main()
{
    int size;
    std::cin >> size;
    LinkedList * array{ new LinkedList[size]{} };
    createArray(size, array);
    quickSort(array, 0, size - 1);
    printArray(size, array);
    delete [] array;
    return 0;
}
