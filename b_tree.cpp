#include "b_tree.h"

#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

struct Node {
    float znach;
    Node *menshee;
    Node *bolshee;

    vector<float> obhod(vector<float> out) {
        out.push_back(znach);
        if (menshee != nullptr){
            out = menshee->obhod(out);
        }
        if (bolshee != nullptr){
            out = bolshee->obhod(out);
        }
        return out;
    }

    void print(int s, ostream &out) {
        if (this->menshee != nullptr) {
            this->menshee->print(s + 1, out);
        }
        for (int i = 0; i < s; i++) {out << "       ";}
        out << this->znach << endl;
        if (this->bolshee != nullptr) {
            this->bolshee->print(s + 1, out);
        }
    };
};

void Drevo::delN(Node* n) {
    if (n == nullptr) return;
    delN(n->menshee);
    delN(n->bolshee);
    delete n;
}

Drevo::~Drevo() {
    delN(golova);
    golova = nullptr;
}

Drevo::Drevo() {
    this->golova = nullptr;
}

Drevo::Drevo(float znachenie) {
    this->golova = nullptr;
    this->dobavit(znachenie);
}

void Drevo::dobavit(float znachenie) {
    Node *a = new Node;
    a->znach = znachenie;
    a->menshee = nullptr;
    a->bolshee = nullptr;

    if (this->golova == nullptr) {
        this->golova = a;
        return;
    };

    Node *tekuschiy = this->golova;
    while (true) {
        if (tekuschiy->znach > znachenie && tekuschiy->menshee != nullptr) {
            tekuschiy = tekuschiy->menshee;
        } else if (tekuschiy->znach < znachenie && tekuschiy->bolshee != nullptr) {
            tekuschiy = tekuschiy->bolshee;
        }
        if (tekuschiy->znach > znachenie && tekuschiy->menshee == nullptr) {
            tekuschiy->menshee = a;
            return;
        } else if (tekuschiy->znach < znachenie && tekuschiy->bolshee == nullptr) {
            tekuschiy->bolshee = a;
            return;
        }
        if (tekuschiy->menshee == nullptr && tekuschiy->bolshee == nullptr) {
            break;
        }
    }
    if (tekuschiy->znach > znachenie) {
        tekuschiy->menshee = a;
    } else if (tekuschiy->znach < znachenie) {
        tekuschiy->bolshee = a;
    }
}

void Drevo::udalit(float znachenie) {
    if (znachenie < golova->znach) {
        golova->menshee = del(golova->menshee, znachenie);
    }
    else if (znachenie > golova->znach) {
        golova->bolshee = del(golova->bolshee, znachenie);
    }
    else {
        if (golova->menshee == nullptr) {
            Node* cur = golova->bolshee;
            delete golova;
        }
        if (golova->bolshee == nullptr) {
            Node* cur = golova->menshee;
            delete golova;
        }
        else {
            Node* cur = golova->bolshee;
            while (cur->menshee != nullptr) {
                cur = cur->menshee;
            }
            golova->znach = cur->znach;
            golova->bolshee = del(golova->bolshee, cur->znach);
        }
    }
}

void Drevo::print(ostream& x) {
    if (this->golova == nullptr) {return;}
    this->golova->print(0, x);
}

void Drevo::zapis(const std::string filename) {
    ofstream outFile(filename);
    if (!outFile.is_open()) {
        cerr << "Error " << filename << endl;
        return;
    }
    this->print(outFile);
    outFile.close();
}

Node* Drevo::del(Node* golova, float znachenie) {
    if (golova == nullptr) return nullptr;

    if (znachenie < golova->znach) {
        golova->menshee = del(golova->menshee, znachenie);
    }
    else if (znachenie > golova->znach) {
        golova->bolshee = del(golova->bolshee, znachenie);
    }
    else {
        if (golova->menshee == nullptr) {
            Node* cur = golova->bolshee;
            delete golova;
            return cur;
        }
        if (golova->bolshee == nullptr) {
            Node* cur = golova->menshee;
            delete golova;
            return cur;
        }
        Node* minRight = golova->bolshee;
        while (minRight->menshee != nullptr)
            minRight = minRight->menshee;
        golova->znach = minRight->znach;
        golova->bolshee = del(golova->bolshee, minRight->znach);
    }
    return golova;
}

vector<float> Drevo::obhod() {
    vector<float> out;
    return this->golova->obhod(out);
}

void Drevo::merge(vector<Drevo*> drevo) {
    vector<float> s;
    for (int i = 0; i < drevo.size(); i++) {
        s = drevo[i]->obhod();
        for (int j = 0; j < s.size(); j++) {
            this->dobavit(s[j]);
        }
    }
}

int Drevo::naity(float znachenie) {
    vector<float> s = this->obhod();
    for (int i = 0; i < s.size(); i++) {
        if (znachenie == s[i]) {
            return i;
        }
    }
    return -1;
}

Drevo::Drevo(Drevo&& other) noexcept {
    this->golova = other.golova;
    other.golova = nullptr;
}

Drevo::Drevo(const Drevo& other) {
    this->golova = copyNode(other.golova);
}

Node* Drevo::copyNode(Node* n) {
    if (n == nullptr) return nullptr;
    Node* a = new Node;
    a->znach = n->znach;
    a->menshee = copyNode(n->menshee);
    a->bolshee = copyNode(n->bolshee);
    return a;
}

ostream& operator<< (std::ostream& out, Drevo& drevo) {
    drevo.print(out);
    return out;
}
