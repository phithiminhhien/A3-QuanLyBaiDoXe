#ifndef BANGGIA_H
#define BANGGIA_H

#include <string>
#include "PhuongTien.h"

using namespace std;

// Lop co so BangGia
class BangGia {
public:
    virtual ~BangGia();

    virtual double tinhPhi(
        long long soPhut,
        const PhuongTien& xe
    ) const = 0;

    virtual string tenBangGia() const = 0;
};

// Bang gia theo gio
class GiaTheoGio : public BangGia {
private:
    double donGia;

public:
    GiaTheoGio(double gia = 5000);

    double tinhPhi(
        long long soPhut,
        const PhuongTien& xe
    ) const override;

    string tenBangGia() const override;
};

// Bang gia theo luot
class GiaTheoLuot : public BangGia {
private:
    double donGia;

public:
    GiaTheoLuot(double gia = 15000);

    double tinhPhi(
        long long soPhut,
        const PhuongTien& xe
    ) const override;

    string tenBangGia() const override;
};

// Bang gia bac thang
class GiaBacThang : public BangGia {
private:
    double giaGioDau;
    double giaGioTiep;

public:
    GiaBacThang(
        double dau = 10000,
        double tiep = 5000
    );

    double tinhPhi(
        long long soPhut,
        const PhuongTien& xe
    ) const override;

    string tenBangGia() const override;
};

#endif
