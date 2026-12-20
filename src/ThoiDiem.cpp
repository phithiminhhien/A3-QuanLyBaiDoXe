#include "../include/ThoiDiem.h"
#include <iostream>
#include <iomanip>

using namespace std;

// Dinh nghia cac bien thoi gian
int thangHienTai;
int namHienTai;
int soNgayTrongThang;

// Kiem tra nam nhuan
bool laNamNhuan(int nam) {
    return (nam % 400 == 0) ||
           (nam % 4 == 0 && nam % 100 != 0);
}

// Xac dinh so ngay trong thang
int tinhSoNgayTrongThang(int thang, int nam) {
    if (thang == 2) {
        return laNamNhuan(nam) ? 29 : 28;
    }

    if (thang == 4 || thang == 6 ||
        thang == 9 || thang == 11) {
        return 30;
    }

    return 31;
}

// Khoi tao thoi diem
ThoiDiem::ThoiDiem(int n, int g, int p)
    : ngay(n), gio(g), phut(p) {
}

int ThoiDiem::getNgay() const {
    return ngay;
}

int ThoiDiem::getGio() const {
    return gio;
}

int ThoiDiem::getPhut() const {
    return phut;
}

long long ThoiDiem::doiRaPhut() const {
    return (long long)ngay * 1440 + gio * 60 + phut;
}

// Toan tu tru
long long ThoiDiem::operator-(const ThoiDiem& t) const {
    return doiRaPhut() - t.doiRaPhut();
}

// Toan tu so sanh
bool ThoiDiem::operator<(const ThoiDiem& t) const {
    return doiRaPhut() < t.doiRaPhut();
}

void ThoiDiem::hienThi() const {
    cout << "Ngay " << ngay << " - "
         << gio << ":" << setw(2) << setfill('0')
         << phut << setfill(' ');
}