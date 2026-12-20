#include "../include/ChoDo.h"
#include <iostream>
#include <iomanip>

using namespace std;

ChoDo::ChoDo(int so)
    : soCho(so), dangSuDung(false), maVe("") {
}

int ChoDo::getSoCho() const {
    return soCho;
}

bool ChoDo::conTrong() const {
    return !dangSuDung;
}

string ChoDo::getMaVe() const {
    return maVe;
}

void ChoDo::datCho(const string& ma) {
    dangSuDung = true;
    maVe = ma;
}

void ChoDo::giaiPhong() {
    dangSuDung = false;
    maVe = "";
}

void ChoDo::hienThi() const {
    cout << "[" << setw(2) << soCho << "]";

    if (dangSuDung) {
        cout << " X ";
    }
    else {
        cout << " O ";
    }
}