// HackerRank - Attribute Parser (HRML)
//
// Task:
// Parse a custom markup language (HRML) of N lines consisting of nested
// opening tags (<tag-name attr1 = "val1" attr2 = "val2" ...>) and closing tags
// (</tag-name>). Only opening tags can have attributes, and tags can be nested.
// Then answer Q queries referencing attributes via dot-separated nested tag
// paths followed by '~' and the attribute name (e.g., tag1.tag2~name).
// Print the attribute value for each query, or "Not Found!" if missing.
//
// Input Format:
//   Line 1: two space-separated integers N and Q
//   Next N lines: opening tags (0 or more attributes) or closing tags
//     (spaces around '='; no space after last value; no space after tag name
//     if there are no attributes)
//   Next Q lines: queries of the form tag1.tag2...tagm~attr-name (m >= 1)
//
// Constraints:
//   - 1 <= N <= 20
//   - 1 <= Q <= 20
//   - Each HRML line has at most 200 characters
//   - Each attribute query has at most 200 characters
//   - Tag names are unique; HRML nesting is valid; tags may have 0 attributes
//
// Output Format:
//   For each of the Q queries, print the attribute value (without quotes) or
//   "Not Found!" (without quotes) if the attribute does not exist.
//
// Sample Input:
//   4 3
//   <tag1 value = "HelloWorld">
//   <tag2 name = "Name1">
//   </tag2>
//   </tag1>
//   tag1.tag2~name
//   tag1~name
//   tag1~value
//
// Sample Output:
//   Name1
//   Not Found!
//   HelloWorld

#include <iostream>
#include <sstream>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
    
    // Turns off synchronization between C++'s standard streams 
    //   Disabling sync removes that coordination overhead, making std::cin and 
    //   std::cout significantly faster
    ios::sync_with_stdio(false);

    // Unties std::cin from std::cout
    //   When std::cin and std::cout are tied, reading from std::cin automatically 
    //   flushes std::cout first. Flushing on every input read is helpful in interactive
    //   prompts (so a question shows up before you type), but in batch/judge input it 
    //   wastes time
    cin.tie(nullptr);

    int n;
    int q;

    if (!(cin >> n >> q)) {
        return 0;
    }

    // Consume trailing newline after N and Q
    string line;
    getline(cin, line);  

    unordered_map<string, string> attr_map;
    vector<string> tag_stack;

    for (int i = 0; i < n; ++i) {
        getline(cin, line);

        // Trim leading and trailing white space
        size_t first = line.find_first_not_of(" \t\r\n");
        if (first == string::npos) {
            continue;
        }

        size_t last = line.find_last_not_of(" \t\r\n");
        line = line.substr(first, last - first + 1);

        if (line.size() >= 2 && line[0] == '<' && line[1] == '/') {
            // Closing tag: </tag-name>
            if (!tag_stack.empty()) {
                tag_stack.pop_back();
            }
        }
        else if (!line.empty() && line.front() == '<' && line.back() == '>') {
            // Opening tag: <tag-name attr1 = "val1" ...>
            string inner = line.substr(1, line.size() - 2);

            // An input string stream that lets you read and parse data from a 
            // std::string the exact same way you read from std::cin
            istringstream iss(inner);

            string tag_name;
            if (!(iss >> tag_name)) {
                continue;
            }
            tag_stack.push_back(tag_name);

            // Build current nested path: e.g tag1.tag2
            string path;
            for (size_t idx = 0; idx < tag_stack.size(); ++idx) {
                if (idx > 0) {
                    path += '.';
                }
                path += tag_stack[idx];
            }

            // Parse attribute pairs: <attr-name> = "<value>"
            string attr_name;
            string eq;
            string raw_val;
            while (iss >> attr_name >> eq >> raw_val) {
                if (raw_val.size() >= 2 && raw_val.front() == '"' && raw_val.back() == '"') {
                    string val = raw_val.substr(1, raw_val.size() - 2);
                    attr_map[path + "~" + attr_name] = move(val);
                }
            }
        }
    }

    for (int i = 0; i < q; ++i) {
        string query;
        getline(cin, query);

        size_t first = query.find_first_not_of(" \t\r\n");
        if (first != string::npos) {
            size_t last = query.find_last_not_of(" \t\r\n");
            query = query.substr(first, last - first + 1);
        } else {
            query.clear();
        }

        auto it = attr_map.find(query);
        if (it != attr_map.end()) {
            cout << it->second << '\n';
        } else {
            cout << "Not found!" << '\n';
        }
    }

    return 0;
}
