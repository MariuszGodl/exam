#include<iostream>

using namespace std;

int binarySearch(int array[], int x, int low, int high, bool ascending)
{
        if (low <= high)
        {
                int mid = low + (high - low) / 2;

                if (array[mid] == x)
                {
                        cout << mid << endl;
                        return mid;
                }

                if ((array[mid] < x && ascending) || (array[mid] > x && !ascending))
                {
                        return binarySearch(array, x, mid + 1, high, ascending);
                }

                if ((array[mid] > x && ascending) || (array[mid] < x && !ascending))
                {
                        return binarySearch(array, x, low, mid - 1, ascending);
                }
        }
        cout << "-1" << endl;
        return -1;
}

bool checkIfAscending(int array[], int lenght)
{
        if (lenght == 0 || lenght == 1)
        {
                return true;
        }

        if (array[1] - array[0] <= 0)
        {
                return false;
        }
        return true;
}

int main()
{
        int scenarios;
        int* numbers;
        cin >> scenarios;

        for (int i = 0; i < scenarios; i++)
        {
                int elements_sequence;
                int to_found;
                int element_to_found;
                cin >> elements_sequence;
                numbers = new int[elements_sequence];
                for (int j = 0; j < elements_sequence; j++)
                {
                        cin >> numbers[j];
                }
                cin >> to_found;
                bool ascending = checkIfAscending(numbers, elements_sequence - 1);
                for (int k = 0; k < to_found; k++)
                {
                        cin >> element_to_found;
                        binarySearch(numbers, element_to_found, 0, elements_sequence - 1, ascending);
                }
                delete[] numbers;
        }
        return(0);
}
