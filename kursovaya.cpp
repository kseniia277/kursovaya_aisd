#include <iostream>
#include <fstream>
#include <random>
#include <vector>
#include <algorithm>
#include <chrono>
using namespace std;
const int N = 1000;
void average_case(int* arr, int n)
{
	static mt19937 gen(42);
	uniform_int_distribution<int> dist(-100000, 100000);
	for (int i = 0; i < n; i++)
		arr[i] = dist(gen);
}
void bubble_sort(int* arr, int n)
{
	for (int i = 0; i <= n - 2; i++) 
    {
        bool swapped = false;
        for (int j = 0; j <= n - 2 - i; j++) 
        {
            if (arr[j] > arr[j + 1]) 
            {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) 
        {
            break;
        }
	}
}
	void comb_sort(int* arr, int n)
	{
		int gap = n;
		const double shrink = 1.247;
		bool swapped = true;
		while (gap > 1 or swapped) 
		{
			gap = int(gap / shrink);
			if (gap < 1) 
				gap = 1;
			swapped = false;
			for (int i = 0; i <= n - 1 - gap; i++) 
			{
				if (arr[i] > arr[i + gap]) 
				{
					swap(arr[i], arr[i + gap]);
					swapped = true; 
				}
			}
		}
	}
void copy_array(int* arr1, int* arr2, int n)
{
	for (int i = 0; i < n; i++)
	{
		arr1[i] = arr2[i];
	}
}
double execution_time(void (*sort_func)(int*, int), int* arr, int n)
{
	auto start = chrono::high_resolution_clock::now();
	sort_func(arr, n);
	auto end = chrono::high_resolution_clock::now();
	return chrono::duration<double, micro>(end - start).count();
}
void add_to_file(double* times, int n, ofstream& file)
{
	file << n << ";";
	for (int k = 0; k < 2; k++)
		file << times[k] << ";";
	file << "\n";
}
int main()
{
    ofstream file("res_sort.csv");
	file << "size;bubble;comb\n"; 
    int array_lengths[] = { 10, 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000 };
    for (int i = 0; i < 10; i++)
	{
		int n = array_lengths[i];
		int** datasets = new int*[N];
		for (int j = 0; j < N; j++)
		{
			datasets[j] = new int[n];
			average_case(datasets[j], n);
		}
		int* arr1 = new int[n]; 
		int* arr2 = new int[n];
		double times[2] = { 0.0, 0.0 }; 
		for (int j = 0; j < N; j++)
		{
			copy_array(arr1, datasets[j], n);
			copy_array(arr2, datasets[j], n);
			times[0] += execution_time(bubble_sort, arr1, n);
			times[1] += execution_time(comb_sort, arr2, n);
		}
		times[0] /= N;
		times[1] /= N;
		add_to_file(times, n, file);
		for (int j = 0; j < N; j++)
			delete[] datasets[j];
		delete[] datasets;
		delete[] arr1;
		delete[] arr2;
	}
    file.close();
	cout << "Программа завершила свою работу" << endl;
	return 0;
}