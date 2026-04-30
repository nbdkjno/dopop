#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <iomanip>
#include <sstream>
#include <algorithm>

using namespace std;

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

vector<string> split(const string& str, char delimiter) {
    vector<string> result;
    stringstream ss(str);
    string item;
    while (getline(ss, item, delimiter)) {
        string trimmed = trim(item);
        if (!trimmed.empty()) {
            result.push_back(trimmed);
        }
    }
    return result;
}

int main() {
    setlocale(LC_ALL, "Russian");

    ifstream in("input.txt");
    ofstream out("output.txt");

    if (!in.is_open()) {
        cerr << "Îøèáêà" << endl;
        return 1;
    }

    string first;
    getline(in, first);
    vector<string> parts = split(first, ' ');

    int n = stoi(parts[0]);
    vector<string> names;
    for (int i = 1; i <= n; i++) {
        names.push_back(parts[i]);
    }

    map<string, double> spent;
    map<string, double> norm;

    for (const string& name : names) {
        spent[name] = 0;
        norm[name] = 0;
    }

    string line;
    while (getline(in, line)) {
        line = trim(line);
        if (line.empty()) continue;

        size_t slash = line.find('/');
        string left = line.substr(0, slash);

        vector<string> leftParts = split(left, ' ');
        string payer = leftParts[0];
        double amount = stod(leftParts[1]);

        spent[payer] += amount;

        vector<string> excluded;
        if (slash != string::npos) {
            string right = line.substr(slash + 1);
            excluded = split(right, ',');
        }

        vector<string> included;
        for (const string& name : names) {
            bool isExcluded = false;
            for (const string& ex : excluded) {
                if (ex == name) {
                    isExcluded = true;
                    break;
                }
            }
            if (!isExcluded) {
                included.push_back(name);
            }
        }

        if (!included.empty()) {
            double share = amount / included.size();
            for (const string& name : included) {
                norm[name] += share;
            }
        }
    }

    in.close();

    out << fixed << setprecision(1);
    for (const string& name : names) {
        out << name << " " << spent[name] << " " << norm[name] << endl;
    }
    out << endl;

    vector<pair<string, double>> debtors;
    vector<pair<string, double>> creditors;

    for (const string& name : names) {
        double diff = norm[name] - spent[name];
        if (diff > 0.001) {
            debtors.push_back({ name, diff });
        }
        else if (diff < -0.001) {
            creditors.push_back({ name, -diff });
        }
    }

    size_t i = 0, j = 0;
    while (i < debtors.size() && j < creditors.size()) {
        double trans = min(debtors[i].second, creditors[j].second);
        if (trans > 0.001) {
            out << debtors[i].first << " " << trans << " " << creditors[j].first << endl;
        }
        debtors[i].second -= trans;
        creditors[j].second -= trans;
        if (debtors[i].second < 0.001) i++;
        if (creditors[j].second < 0.001) j++;
    }

    out.close();

    return 0;
}