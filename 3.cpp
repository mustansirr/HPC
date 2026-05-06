#include <iostream>
#include <vector>
#include <omp.h>
#include <random>
#include <climits>
// #include "../utils.hpp"

using namespace std;

vector<int> getRandomVector(int size) {
    vector<int> nums;
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(-1000, 1000); // INT_MAX + INT_MAX == long long 
    while(size--) nums.push_back(dist(gen));
    return nums;   
}

void printVector(vector<int>& nums) {
    for(const int& num : nums) cout << num << " ";
    cout << "\n";
}

int main() {

    int size;
    char choice;

    cout << "Enter number of elements: ";
    cin >> size;

    cout << "Print vector? (y/n): ";
    cin >> choice;

    vector<int> nums = getRandomVector(size);

    if (choice == 'y')
        printVector(nums);

    int min_val = INT_MAX;
    int max_val = INT_MIN;
    long long sum = 0;

    // PARALLEL REDUCTION
    #pragma omp parallel for reduction(min:min_val) reduction(max:max_val) reduction(+:sum)
    for (int i = 0; i < size; i++) {

        if (nums[i] < min_val)
            min_val = nums[i];

        if (nums[i] > max_val)
            max_val = nums[i];

        sum += nums[i];
    }

    double avg = (double)sum / size;

    cout << "\n--- RESULTS ---\n";

    cout << "Minimum Value : " << min_val << endl;
    cout << "Maximum Value : " << max_val << endl;
    cout << "Sum           : " << sum << endl;
    cout << "Average       : " << avg << endl;

    return 0;
}