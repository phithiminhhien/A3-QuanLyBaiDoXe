#ifndef PHUONGTIEN_H
#define PHUONGTIEN_H

#include <string>
#include <memory>

using namespace std;

class BangGia;

// Lop co so PhuongTien
class PhuongTien {
protected:
    string bienSo;

public:
    PhuongTien(string bs);
    virtual ~PhuongTien();

    string getBienSo() const;

    virtual double tinhPhi(
        long long soPhut,
        const BangGia& bangGia
    ) const = 0;

    virtual int kichThuocChiem() const = 0;
    virtual string loaiXe() const = 0;
};

// Lop XeHaiBanh
class XeHaiBanh : public PhuongTien {
public:
    XeHaiBanh(string bs);
    virtual ~XeHaiBanh();

    double tinhPhi(
        long long soPhut,
        const BangGia& bangGia
    ) const override;

    int kichThuocChiem() const override {
        return 1;
    }

    string loaiXe() const override {
        return "Xe hai banh";
    }
};

// Lop XeMay
class XeMay : public XeHaiBanh {
public:
    XeMay(string bs);
    ~XeMay();

    double tinhPhi(
        long long soPhut,
        const BangGia& bangGia
    ) const override;

    int kichThuocChiem() const override {
        return 1;
    }

    string loaiXe() const override {
        return "Xe may";
    }
};

// Lop XeDien
class XeDien : public XeMay {
public:
    XeDien(string bs);
    ~XeDien();

    double tinhPhi(
        long long soPhut,
        const BangGia& bangGia
    ) const override;

    string loaiXe() const override {
        return "Xe dap dien";
    }
};

// Lop XeOTo
class XeOTo : public PhuongTien {
public:
    XeOTo(string bs);
    ~XeOTo();

    double tinhPhi(
        long long soPhut,
        const BangGia& bangGia
    ) const override;

    int kichThuocChiem() const override {
        return 4;
    }

    string loaiXe() const override {
        return "O to";
    }
};

// Factory tao phuong tien
class PhuongTienFactory {
public:
    static unique_ptr<PhuongTien> taoPhuongTien(
        int loai,
        const string& bienSo
    );
};

#endif
