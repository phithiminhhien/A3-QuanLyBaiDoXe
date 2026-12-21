#include "../include/BangGia.h"

BangGia::~BangGia() {
}

// Bang gia theo gio
GiaTheoGio::GiaTheoGio(double gia)
    : donGia(gia) {
}

double GiaTheoGio::tinhPhi(
    long long soPhut,
    const PhuongTien& xe
) const {
    int soGio = (int)((soPhut + 59) / 60);

    if (soGio < 1) {
        soGio = 1;
    }

    return soGio * donGia * xe.kichThuocChiem();
}

string GiaTheoGio::tenBangGia() const {
    return "Theo gio";
}

// Bang gia theo luot
GiaTheoLuot::GiaTheoLuot(double gia)
    : donGia(gia) {
}

double GiaTheoLuot::tinhPhi(
    long long,
    const PhuongTien& xe
) const {
    return donGia * xe.kichThuocChiem();
}

string GiaTheoLuot::tenBangGia() const {
    return "Theo luot co dinh";
}

// Bang gia bac thang
GiaBacThang::GiaBacThang(double dau, double tiep)
    : giaGioDau(dau), giaGioTiep(tiep) {
}

double GiaBacThang::tinhPhi(
    long long soPhut,
    const PhuongTien& xe
) const {
    int soGio = (int)((soPhut + 59) / 60);

    if (soGio < 1) {
        soGio = 1;
    }

    double tien = giaGioDau +
                  (soGio - 1) * giaGioTiep;

    return tien * xe.kichThuocChiem();
}

string GiaBacThang::tenBangGia() const {
    return "Bac thang";
}