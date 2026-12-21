#include "../include/Ve.h"

// Lop Ve
Ve::Ve(
    string ma,
    string bs,
    unique_ptr<PhuongTien> p,
    ThoiDiem vao,
    shared_ptr<const BangGia> gia
)
    : maVe(ma),
      bienSo(bs),
      xe(move(p)),
      thoiDiemVao(vao),
      bangGiaLucVao(gia) {
}

Ve::~Ve() {
}

string Ve::getTenBangGiaLucVao() const {
    if (bangGiaLucVao != nullptr) {
        return bangGiaLucVao->tenBangGia();
    }

    return "Ve thang";
}

string Ve::getMaVe() const {
    return maVe;
}

void Ve::setMaVe(const string& ma) {
    maVe = ma;
}

string Ve::getBienSo() const {
    return bienSo;
}

PhuongTien* Ve::getXe() const {
    return xe.get();
}

ThoiDiem Ve::getThoiDiemVao() const {
    return thoiDiemVao;
}

// VeLuot
VeLuot::VeLuot(
    string ma,
    string bs,
    unique_ptr<PhuongTien> p,
    ThoiDiem vao,
    shared_ptr<const BangGia> gia
)
    : Ve(ma, bs, move(p), vao, gia) {
}

VeLuot::~VeLuot() {
}

double VeLuot::tinhPhi(
    const BangGia&,
    long long soPhut
) const {
    return xe->tinhPhi(soPhut, *bangGiaLucVao);
}

string VeLuot::loaiVe() const {
    return "Ve luot";
}

// VeThang
VeThang::VeThang(
    string ma,
    string bs,
    unique_ptr<PhuongTien> p,
    ThoiDiem vao,
    int hetHan,
    int loai
)
    : Ve(ma, bs, move(p), vao),
      ngayHetHan(hetHan),
      loaiXe(loai) {
}

VeThang::~VeThang() {
}

int VeThang::getNgayHetHan() const {
    return ngayHetHan;
}

int VeThang::getLoaiXe() const {
    return loaiXe;
}

double VeThang::tinhPhi(
    const BangGia&,
    long long
) const {
    return 0;
}

string VeThang::loaiVe() const {
    return "Ve thang";
}