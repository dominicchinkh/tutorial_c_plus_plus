// HackerRank - Breaking the Records (breakingRecords)
//
// Task:
// Maria tracks how many times she breaks her season record for most points
// and least points in a game. The first game's score sets both initial
// records, and counting begins from subsequent games.
//
// Example:
//   scores = [12, 24, 10, 24]
//   Game 0: score=12, min=12, max=12, min_breaks=0, max_breaks=0
//   Game 1: score=24, min=12, max=24, min_breaks=0, max_breaks=1
//   Game 2: score=10, min=10, max=24, min_breaks=1, max_breaks=1
//   Game 3: score=24, min=10, max=24, min_breaks=1, max_breaks=1
//
// Function Signature:
//   breakingRecords(scores[n]) -> int[2]
//   - Index 0: number of times most-points record is broken
//   - Index 1: number of times least-points record is broken
//
// Input Format:
//   Line 1: integer n (number of games)
//   Line 2: n space-separated integers scores[0], scores[1], ..., scores[n-1]
//
// Constraints:
//   - 1 <= n <= 1000
//   - 0 <= scores[i] <= 10^8
//
// Sample Input 0:
//   9
//   10 5 20 20 4 5 2 25 1
//
// Sample Output 0:
//   2 4

// g++ breaking-best-and-worst-records.cpp -o breaking-best-and-worst-records.exe
// OUTPUT_PATH=/dev/stdout ./breaking-best-and-worst-records.exe

#include <algorithm>
#include <climits>
#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

vector<string> split(string_view sv) {
    vector<string> tokens;
    size_t start = 0;

    while (true) {
        size_t end = sv.find(' ', start);
        if (end == string_view::npos) {
            tokens.emplace_back(sv.substr(start));
            break;
        }
        tokens.emplace_back(sv.substr(start, end - start));
        start = end + 1;
    }

    return tokens;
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

vector<int> breakingRecords(vector<int> scores) {
    if (scores.empty()) {
        return {0, 0};
    }

    int max = -1;
    int min = INT_MAX;
    int max_count = -1, min_count = -1;

    for (const auto& score: scores) {
        if (score > max) {
            max = score;
            ++max_count;
        }

        if (score < min) {
            min = score;
            ++min_count;
        }
    }

    return {max_count, min_count};
}

int main() {
    const char* out_path = getenv("OUTPUT_PATH");
    ofstream fout(out_path ? out_path : "");

    string n_temp;
    if (!getline(cin, n_temp)) {
        return 0;
    }
    int n = stoi(ltrim(rtrim(n_temp)));

    string scores_temp;
    if (!getline(cin, scores_temp)) {
        return 0;
    }
    vector<string> score_tokens = split(rtrim(scores_temp));

    vector<int> scores;

    const auto limit = static_cast<std::size_t>(n);
    scores.reserve(limit);

    for (std::size_t i = 0; i < limit && i < score_tokens.size(); ++i) {
        scores.push_back(std::stoi(score_tokens[i]));
    }

    vector<int> result = breakingRecords(scores);

    for (size_t i = 0; i < result.size(); ++i) {
        if (i > 0) {
            fout << ' ';
        }
        fout << result[i];
    }
    fout << '\n';

    return 0;
}
