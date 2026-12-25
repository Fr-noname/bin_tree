#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <vector>

#include "b_tree.h"

using namespace std;


vector<string> split(const string& s, char delim) {
    vector<string> tokens;
    stringstream ss(s);
    string token;

    while (getline(ss, token, delim)) {
        tokens.push_back(token);
    }

    return tokens;
}


int main() {
    string o;
    string oshibka = "mmmm, ne, ne hochu";
    vector <Drevo*> res;

    while (true) {
        cout << "Vashe deistvie?" << endl << "new add del delf index vivod schitat zapis merge end" << endl;
        cin >> o;
        if (o == "new") {
            Drevo* temp = new Drevo();
            res.push_back(temp);
        }
        else if (o == "add") {
            int e;
            int k;
            string stroka;
            cout << "nomer dreva, col-vo elementov, elementi" << endl << "* kazdiy moment s novoi strochki" << endl;
            cin >> e;
            cin >> k;
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            getline(cin, stroka);
            Drevo* s = res[e];
            vector<string> tokens = split(stroka, ' ');
            for (int i = 0; i < tokens.size(); i++) {
                string a = tokens[i];
                if (a.back() == ',') {
                    a.erase(a.end() - 1);
                    tokens[i] = a;
                }
                s->dobavit(stof(a));
            }
            res[e] = s;
        }
        else if (o == "del") {
            int e;
            float n;
            cout << "nomer dreva, element" << endl << "* kazdiy moment s novoi strochki" << endl;
            cin >> e;
            cin >> n;
            res[e]->udalit(n);
        }
        else if (o == "delf") {
            int e;
            cout << "nomer dreva" << endl << "* kazdiy moment s novoi strochki" << endl;
            cin >> e;
            res.erase(res.begin() + e);
        }
        else if (o == "vivod") {
            int e;
            cout << "tip (1-4), nomer dreva" << endl << "* kazdiy moment s novoi strochki" << endl;
            cin >> e;
            res[e]->print();
        }
        else if (o == "schitat") {
            int e;
            int k;
            string filename;
            string stroka;
            cout << "nomer dreva, col-vo elementov, fail" << endl << "* kazdiy moment s novoi strochki" << endl;
            cin >> e;
            cin >> k;
            cin >> filename;
            ifstream file(filename);
            getline(file, stroka);
            Drevo* s = res[e];
            vector<string> tokens = split(stroka, ' ');
            for (int i = 0; i < k; i++) {
                string a = tokens[i];
                if (a.back() == ',') {
                    a.erase(a.end() - 1);
                    tokens[i] = a;
                }
                s->dobavit(stof(a));
            }
            res[e] = s;
        }
        else if (o == "zapis") {
            int e;
            string n;
            cout << "nomer dreva, fail" << endl << "* kazdiy moment s novoi strochki" << endl;
            cin >> e;
            cin >> n;
            res[e]->zapis(n);
        }
        else if (o == "end") {
            return 0;
        }
        else if (o == "index") {
            int e;
            float n;
            cout << "nomer dreva, element" << endl << "* kazdiy moment s novoi strochki" << endl;
            cin >> e;
            cin >> n;
            cout << res[e]->naity(n) << endl;
        }
        else if (o == "merge") {
            int e;
            int k;
            string stroka;
            vector<Drevo*> temp;
            cout << "element, col-vo drev, nomera drev," << endl << "* kazdiy moment s novoi strochki" << endl;
            cin >> e;
            cin >> k;
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            getline(cin, stroka);
            Drevo* s = res[e];
            vector<string> tokens = split(stroka, ' ');
            for (int i = 0; i < tokens.size(); i++) {
                string a = tokens[i];
                if (a.back() == ',') {
                    a.erase(a.end() - 1);
                    temp.push_back(res[stoi(a)]);
                }
            }
            s->merge(temp);
            res[e] = s;
        }
        else {
            cout << oshibka << endl;
        }

    }
}
