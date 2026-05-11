#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <sstream>

using namespace std;

int main() {
    ifstream in("input.txt");
    ofstream out("output.txt");

    int n;
    in >> n;

    vector<string> names(n);
    for (int i = 0; i < n; i++)
        in >> names[i];

    map<string, double> paid;
    map<string, double> should;

    for (string name : names) {
        paid[name] = 0;
        should[name] = 0;
    }

    string line;
    getline(in, line);

    while (getline(in, line)) {
        if (line.empty()) continue;

        stringstream ss(line);

        string payer;
        double amount;

        ss >> payer >> amount;
        paid[payer] += amount;

        vector<string> excluded;
        string slash;

        if (ss >> slash) {
            string rest;
            getline(ss, rest);

            stringstream ss2(rest);
            string name;

            while (getline(ss2, name, ',')) {
                if (name[0] == ' ') name.erase(0, 1);
                excluded.push_back(name);
            }
        }

        vector<string> participants;

        for (string name : names) {
            bool skip = false;
            for (string ex : excluded) {
                if (name == ex) skip = true;
            }
            if (!skip) participants.push_back(name);
        }

        double share = amount / participants.size();

        for (string name : participants)
            should[name] += share;
    }

    for (string name : names)
        out << name << " " << paid[name] << " " << should[name] << endl;

    map<string, double> balance;

    for (string name : names)
        balance[name] = paid[name] - should[name];

    vector<pair<string, double>> debtors, creditors;

    for (string name : names) {
        if (balance[name] < 0)
            debtors.push_back({ name, -balance[name] });
        else if (balance[name] > 0)
            creditors.push_back({ name, balance[name] });
    }

    int i = 0, j = 0;

    while (i < debtors.size() && j < creditors.size()) {
        double x = min(debtors[i].second, creditors[j].second);

        out << debtors[i].first << " " << x << " " << creditors[j].first << endl;

        debtors[i].second -= x;
        creditors[j].second -= x;

        if (debtors[i].second == 0) i++;
        if (creditors[j].second == 0) j++;
    }

    return 0;
}