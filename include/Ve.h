#ifndef VE_H
#define VE_H

#include <string>
#include <memory>
#include "ThoiDiem.h"
#include "PhuongTien.h"
#include "BangGia.h"

using namespace std;

// Lop co so Ve
class Ve {
protected:
    string maVe;
    string bienSo;
    unique_ptr<PhuongTien> xe;
    ThoiDiem thoiDiemVao;

    shared_ptr<const BangGia> bangGiaLucVao;

public:
    Ve(
        string ma,
        string bs,
        unique_ptr<PhuongTien> p,
        ThoiDiem vao,
        shared_ptr<const BangGia> gia = nullptr
    );

    virtual ~Ve();

    string getTenBangGiaLucVao() const;
    string getMaVe() const;
    void setMaVe(const string& ma);
    string getBienSo() const;

    PhuongTien* getXe() const;
    ThoiDiem getThoiDiemVao() const;

    virtual double tinhPhi(
        const BangGia& bangGia,
        long long soPhut
    ) const = 0;

    virtual string loaiVe() const = 0;
};

// Ve luot
class VeLuot : public Ve {
public:
    VeLuot(
        string ma,
        string bs,
        unique_ptr<PhuongTien> p,
        ThoiDiem vao,
        shared_ptr<const BangGia> gia
    );

    ~VeLuot();

    double tinhPhi(
        const BangGia& bangGia,
        long long soPhut
    ) const override;

    string loaiVe() const override;
};

// Ve thang
class VeThang : public Ve {
private:
    int ngayHetHan;
    int loaiXe;

public:
    VeThang(
        string ma,
        string bs,
        unique_ptr<PhuongTien> p,
        ThoiDiem vao,
        int hetHan,
        int loai
    );

    ~VeThang();

    int getNgayHetHan() const;
    int getLoaiXe() const;

    double tinhPhi(
        const BangGia& bangGia,
        long long soPhut
    ) const override;

    string loaiVe() const override;
};

#endif
