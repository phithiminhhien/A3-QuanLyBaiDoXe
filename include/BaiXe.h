#ifndef BAIXE_H
#define BAIXE_H

#include <vector>
#include <memory>
#include <utility>

#include "ThoiDiem.h"
#include "PhuongTien.h"
#include "BangGia.h"
#include "Ve.h"
#include "ChoDo.h"

using namespace std;

// Luu lich su gui xe
class PhienGui {
public:
    ThoiDiem vao;
    ThoiDiem ra;
    int soCho;
    double tien;

    PhienGui(
        ThoiDiem v,
        ThoiDiem r,
        int s,
        double t
    );
};

// Lop quan ly bai xe
class BaiXe {
private:
    vector<unique_ptr<ChoDo>> danhSachCho;
    vector<unique_ptr<Ve>> danhSachVe;
    vector<unique_ptr<VeThang>> danhSachTheThang;
    vector<PhienGui> lichSu;

    vector<pair<int, double>> doanhThuVeThang;

    shared_ptr<BangGia> bangGia;
    int demMaVe;

public:
    BaiXe(int soCho);
    ~BaiXe();

    shared_ptr<const BangGia> getBangGiaHienTai() const;

    string taoMaVe();

    int soChoTrong() const;

    VeThang* timTheThang(
        const string& bs,
        int ngay
    );

    bool dangKyTheThang(unique_ptr<VeThang> the);

    bool xeVao(unique_ptr<Ve> ve);

    bool xeRa(
        const string& maVe,
        ThoiDiem thoiDiemRa
    );

    void hienThiSoDo() const;

    void doiBangGia(
        int loai,
        double gia1,
        double gia2 = 0
    );

    void thongKe(int ngay) const;

    string getTenBangGia() const;
};

#endif
