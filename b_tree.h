//
// Created by USER on 13.12.2026.
//

#ifndef KC_BIN_TREE_B_TREE_H
#define KC_BIN_TREE_B_TREE_H
#include <iostream>
#include <string>
#include <vector>

struct Node;
class Drevo {
    public:
        Node* golova;
        Drevo();
        Drevo(float znachenie);
        ~Drevo();

        void dobavit(float znachenie);
        void udalit(float znachenie);
        void print(std::ostream& out = std::cout);
        void zapis(const std::string filename);
        void merge(std::vector<Drevo*> drevo);
        void delN(Node* drevo);
        int naity(float znachenie);

        std::vector<float> obhod();
        Node* del(Node* golova, float znachenie);
    friend std::ostream& operator<< (std::ostream& out, const Drevo& drevo);
};
#endif //KC_BIN_TREE_B_TREE_H
