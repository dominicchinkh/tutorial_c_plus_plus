// An array is a data structure that stores elements of the same type in a
// contiguous block of memory. In an array, A, of size N, each memory
// location has some unique index, i (where 0 <= i < N), that can be
// referenced as A[i] or Ai.
//
// Your task is to reverse an array of integers.
//
// Note: 
//   If you've already solved our C++ domain's Arrays Introduction challenge,
//   you may want to skip this.
//
// Example:
//   A = [1, 2, 3]
//   Return [3, 2, 1].
//
// Function Description:
//   Complete the function reverseArray with the following parameter(s):
//   - int A[n]: the array to reverse
//
// Returns:
//   - int[n]: the reversed array
//
// Input Format
//   The first line contains an integer, N, the number of integers in A.
//   The second line contains N space-separated integers that make up A.
//
// Constraints
//   - 1 <= N <= 10^3
//   - 1 <= A[i] <= 10^4, where A[i] is the ith integer in A

// Compile: g++ 2d-array/reverseArray.cpp -o main.exe
// Execute: OUTPUT_PATH=/dev/stdout ./main.exe

#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'reverseArray' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts INTEGER_ARRAY a as parameter.
 */

vector<int> reverseArray(vector<int> a) {
    int left = 0;
    int right = static_cast<int>(a.size()) - 1;
    
    while (left < right) {
        swap(a[left], a[right]);
        ++left;
        --right;
    }
    
    return a;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string arr_count_temp;
    getline(cin, arr_count_temp);

    int arr_count = stoi(ltrim(rtrim(arr_count_temp)));

    string arr_temp_temp;
    getline(cin, arr_temp_temp);

    vector<string> arr_temp = split(rtrim(arr_temp_temp));

    vector<int> arr(arr_count);

    for (int i = 0; i < arr_count; i++) {
        int arr_item = stoi(arr_temp[i]);

        arr[i] = arr_item;
    }

    vector<int> res = reverseArray(arr);

    for (size_t i = 0; i < res.size(); i++) {
        fout << res[i];

        if (i != res.size() - 1) {
            fout << " ";
        }
    }

    fout << "\n";
    fout.close();

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), [](unsigned char ch) { return !isspace(ch); })
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), [](unsigned char ch) { return !isspace(ch); }).base(),
        s.end()
    );

    return s;
}

vector<string> split(const string &str) {
    vector<string> tokens;

    string::size_type start = 0;
    string::size_type end = 0;

    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));

        start = end + 1;
    }

    tokens.push_back(str.substr(start));

    return tokens;
}
