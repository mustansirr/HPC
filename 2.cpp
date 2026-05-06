#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <omp.h>

using namespace std;
using namespace chrono;

// GENERATE RANDOM ARRAY
vector<int> getRandomVector(int n) {

    vector<int> nums(n);

    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<int> dist(1, 1000);

    for (int i = 0; i < n; i++)
        nums[i] = dist(gen);

    return nums;
}

// PRINT ARRAY
void printVector(vector<int>& nums) {

    for (int x : nums)
        cout << x << " ";

    cout << endl;
}

// NORMAL BUBBLE SORT
void normalBubbleSort(vector<int>& nums) {

    int n = nums.size();

    for (int i = 0; i < n - 1; i++) {

        for (int j = 0; j < n - i - 1; j++) {

            if (nums[j] > nums[j + 1])
                swap(nums[j], nums[j + 1]);
        }
    }
}

// PARALLEL BUBBLE SORT
void parallelBubbleSort(vector<int>& nums) {

    int n = nums.size();

    for (int k = 0; k < n; k++) {

        // EVEN PHASE
        if (k % 2 == 0) {

            #pragma omp parallel for
            for (int i = 0; i < n - 1; i += 2) {

                if (nums[i] > nums[i + 1])
                    swap(nums[i], nums[i + 1]);
            }
        }

        // ODD PHASE
        else {

            #pragma omp parallel for
            for (int i = 1; i < n - 1; i += 2) {

                if (nums[i] > nums[i + 1])
                    swap(nums[i], nums[i + 1]);
            }
        }
    }
}

// MERGE FUNCTION
void merge(vector<int>& nums, int left, int mid, int right) {

    vector<int> temp;

    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {

        if (nums[i] < nums[j])
            temp.push_back(nums[i++]);
        else
            temp.push_back(nums[j++]);
    }

    while (i <= mid)
        temp.push_back(nums[i++]);

    while (j <= right)
        temp.push_back(nums[j++]);

    for (int k = left; k <= right; k++)
        nums[k] = temp[k - left];
}

// NORMAL MERGE SORT
void normalMergeSort(vector<int>& nums, int left, int right) {

    if (left >= right)
        return;

    int mid = (left + right) / 2;

    normalMergeSort(nums, left, mid);
    normalMergeSort(nums, mid + 1, right);

    merge(nums, left, mid, right);
}

// PARALLEL MERGE SORT
void parallelMergeSort(vector<int>& nums, int left, int right) {

    if (left >= right)
        return;

    int mid = (left + right) / 2;

    #pragma omp parallel sections
    {
        #pragma omp section
        parallelMergeSort(nums, left, mid);

        #pragma omp section
        parallelMergeSort(nums, mid + 1, right);
    }

    merge(nums, left, mid, right);
}

// MEASURE TIME
void calculateTime(string name, void (*sortFunc)(vector<int>&), vector<int> nums) {

    auto start = high_resolution_clock::now();

    sortFunc(nums);

    auto end = high_resolution_clock::now();

    double time = duration<double, milli>(end - start).count();

    cout << name << " Time: " << time << " ms" << endl;
}

// OVERLOAD FOR MERGE SORT
void calculateMergeTime(
    string name,
    void (*sortFunc)(vector<int>&, int, int),
    vector<int> nums
) {

    auto start = high_resolution_clock::now();

    sortFunc(nums, 0, nums.size() - 1);

    auto end = high_resolution_clock::now();

    double time = duration<double, milli>(end - start).count();

    cout << name << " Time: " << time << " ms" << endl;
}

int main() {

    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> nums = getRandomVector(n);

    cout << "\n--- BUBBLE SORT ---\n";

    calculateTime("Sequential Bubble Sort", normalBubbleSort, nums);

    calculateTime("Parallel Bubble Sort", parallelBubbleSort, nums);

    cout << "\n--- MERGE SORT ---\n";

    calculateMergeTime("Sequential Merge Sort", normalMergeSort, nums);

    calculateMergeTime("Parallel Merge Sort", parallelMergeSort, nums);

    return 0;
}