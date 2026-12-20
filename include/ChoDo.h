#ifndef CHODO_H
#define CHODO_H

#include <string>

using namespace std;

class ChoDo {
private:
    int soCho;
    bool dangSuDung;
    string maVe;

public:
    ChoDo(int so);

    int getSoCho() const;
    bool conTrong() const;
    string getMaVe() const;

    void datCho(const string& ma);
    void giaiPhong();
    void hienThi() const;
};

#endif
