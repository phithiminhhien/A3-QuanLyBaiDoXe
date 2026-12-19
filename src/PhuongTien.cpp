#include "../include/PhuongTien.h"
#include "../include/BangGia.h"

// PhuongTien
PhuongTien::PhuongTien(string bs)
    : bienSo(bs) {
}

PhuongTien::~PhuongTien() {
}

string PhuongTien::getBienSo() const {
    return bienSo;
}

// XeHaiBanh
XeHaiBanh::XeHaiBanh(string bs)
    : PhuongTien(bs) {
}

XeHaiBanh::~XeHaiBanh() {
}

double XeHaiBanh::tinhPhi(
    long long soPhut,
    const BangGia& bangGia
) const {
    return bangGia.tinhPhi(soPhut, *this);
}

// XeMay
XeMay::XeMay(string bs)
    : XeHaiBanh(bs) {
}

XeMay::~XeMay() {
}

double XeMay::tinhPhi(
    long long soPhut,
    const BangGia& bangGia
) const {
    return bangGia.tinhPhi(soPhut, *this);
}

// XeDien
XeDien::XeDien(string bs)
    : XeMay(bs) {
}

XeDien::~XeDien() {
}

double XeDien::tinhPhi(
    long long soPhut,
    const BangGia& bangGia
) const {
    return bangGia.tinhPhi(soPhut, *this);
}

// XeOTo
XeOTo::XeOTo(string bs)
    : PhuongTien(bs) {
}

XeOTo::~XeOTo() {
}

double XeOTo::tinhPhi(
    long long soPhut,
    const BangGia& bangGia
) const {
    return bangGia.tinhPhi(soPhut, *this);
}

// Factory
unique_ptr<PhuongTien> PhuongTienFactory::taoPhuongTien(
    int loai,
    const string& bienSo
) {
    if (loai == 1) {
        return make_unique<XeMay>(bienSo);
    }

    if (loai == 2) {
        return make_unique<XeDien>(bienSo);
    }

    if (loai == 3) {
        return make_unique<XeOTo>(bienSo);
    }

    return nullptr;
}