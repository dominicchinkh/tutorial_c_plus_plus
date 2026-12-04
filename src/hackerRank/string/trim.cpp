#include <algorithm>
#include <iostream>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

int main()
{
    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));
    cout << n << endl;

    return 0;
}

string ltrim(const string& s) {
    auto it = find_if(s.begin(), s.end(), [](unsigned char ch) {
        return !isspace(ch);
    });
    return string(it, s.end());
}

string rtrim(const string& s) {
    auto it = find_if(s.rbegin(), s.rend(), [](unsigned char ch) {
        return !isspace(ch);
    });
    return string(s.begin(), it.base());
}