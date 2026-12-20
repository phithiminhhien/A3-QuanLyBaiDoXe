#ifndef THOIDIEM_H
#define THOIDIEM_H

class ThoiDiem {
private:
    int ngay;
    int gio;
    int phut;

public:
    ThoiDiem(int n = 1, int g = 0, int p = 0);
    int getNgay() const;
    int getGio() const;
    int getPhut() const;
    long long doiRaPhut() const;

    long long operator-(const ThoiDiem& t) const;
    bool operator<(const ThoiDiem& t) const;

    void hienThi() const;
};

// Thong tin thang va nam hien tai
extern int thangHienTai;
extern int namHienTai;
extern int soNgayTrongThang;

// Cac ham xu ly ngay thang
bool laNamNhuan(int nam);
int tinhSoNgayTrongThang(int thang, int nam);

#endif
