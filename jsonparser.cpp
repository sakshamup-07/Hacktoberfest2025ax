#include <iostream>
#include <sstream>
#include <map>
#include <vector>
#include <cctype>
using namespace std;

class Json {
    map<string, string> dict;
public:
    void parse(const string& input) {
        string key, value;
        bool inKey = true, inString = false;
        for (size_t i=0; i<input.size(); i++) {
            char c = input[i];
            if (c == '\"') {
                inString = !inString;
                continue;
            }
            if (inString) {
                if (inKey) key += c;
                else value += c;
            } else {
                if (c == ':') inKey = false;
                else if (c == ',' || c == '}') {
                    if (!key.empty() && !value.empty()) {
                        dict[key] = value;
                        key.clear(); value.clear();
                        inKey = true;
                    }
                }
            }
        }
    }
    void print() {
        for (auto &p : dict) 
            cout << p.first << " -> " << p.second << endl;
    }
};

int main() {
    string data = "{\"name\":\"Ajay\",\"lang\":\"C++\",\"use\":\"opensource\"}";
    Json j;
    j.parse(data);
    j.print();
}
