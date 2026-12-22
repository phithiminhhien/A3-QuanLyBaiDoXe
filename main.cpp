#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>

#include "include/ThoiDiem.h"
#include "include/BaiXe.h"

using namespace std;

const double GIA_VE_THANG = 200000;

// PHAN 1. CAC HAM NHAP DU LIEU

// Nhap so nguyen
int nhapSoNguyen(string thongBao, int min, int max) {
    string dong;
    int giaTri;

    while (true) {
        cout << thongBao;
        getline(cin, dong);

        stringstream ss(dong);

        if (dong.empty()) {
            cout << "Khong duoc de trong! Nhap lai.\n";
            continue;
        }

        char kyTuThua;

        if (!(ss >> giaTri) || (ss >> kyTuThua)) {
            cout << "Du lieu khong hop le! Hay nhap so nguyen.\n";
            continue;
        }

        if (giaTri < min || giaTri > max) {
            cout << "Gia tri phai tu "
                 << min << " den " << max << "!\n";
            continue;
        }

        return giaTri;
    }
}

// Nhap chuoi khong duoc rong
string nhapChuoi(string thongBao) {
    string s;

    while (true) {
        cout << thongBao;
        getline(cin, s);

        bool chiCoKhoangTrang = true;

        for (char c : s) {
            if (c != ' ' && c != '\t') {
                chiCoKhoangTrang = false;
                break;
            }
        }

        if (chiCoKhoangTrang) {
            cout << "Khong duoc de trong! Nhap lai.\n";
        }
        else {
            return s;
        }
    }
}

// Nhap thoi diem
ThoiDiem nhapThoiDiem() {
    int ngay = nhapSoNguyen(
        "Nhap ngay: ", 1, soNgayTrongThang
    );

    int gio = nhapSoNguyen(
        "Nhap gio (0-23): ", 0, 23
    );

    int phut = nhapSoNguyen(
        "Nhap phut (0-59): ", 0, 59
    );

    return ThoiDiem(ngay, gio, phut);
}

// PHAN 2. CAC HAM CHUC NANG

// CHUC NANG 1: XE VAO
void chucNangXeVao(BaiXe& baiXe) {
    cout << "\n===== XE VAO BAI =====\n";
    cout << "1. Xe may\n";
    cout << "2. Xe dap dien\n";
    cout << "3. O to\n";

    int loai = nhapSoNguyen("Chon loai xe: ", 1, 3);

    string bienSo = nhapChuoi("Nhap bien so gia: ");
    ThoiDiem vao = nhapThoiDiem();

    // Kiem tra the thang
    VeThang* the = baiXe.timTheThang(
        bienSo, vao.getNgay()
    );

    if (the != nullptr) {
        if (the->getLoaiXe() != loai) {
            cout << "Loai xe khong khop voi dang ky the thang!\n";
            return;
        }

        cout << "Su dung the thang con han.\n";

        unique_ptr<PhuongTien> xe =
            PhuongTienFactory::taoPhuongTien(loai, bienSo);

        unique_ptr<Ve> ve = make_unique<VeThang>(
            "",
            bienSo,
            move(xe),
            vao,
            the->getNgayHetHan(),
            loai
        );

        baiXe.xeVao(move(ve));
    }
    else {
        unique_ptr<PhuongTien> xe =
            PhuongTienFactory::taoPhuongTien(loai, bienSo);

        unique_ptr<Ve> ve = make_unique<VeLuot>(
            "",
            bienSo,
            move(xe),
            vao,
            baiXe.getBangGiaHienTai()
        );

        baiXe.xeVao(move(ve));
    }
}

// CHUC NANG 2: XE RA
void chucNangXeRa(BaiXe& baiXe) {
    cout << "\n===== XE RA BAI =====\n";

    string maVe = nhapChuoi("Nhap ma ve: ");

    cout << "Nhap thoi diem xe ra:\n";
    ThoiDiem ra = nhapThoiDiem();

    baiXe.xeRa(maVe, ra);
}

// CHUC NANG 3: DANG KY VE THANG
void chucNangDangKyVeThang(BaiXe& baiXe) {
    cout << "\n===== DANG KY VE THANG =====\n";

    string bienSo = nhapChuoi("Nhap bien so gia: ");

    cout << "1. Xe may\n";
    cout << "2. Xe dap dien\n";
    cout << "3. O to\n";

    int loai = nhapSoNguyen("Chon loai xe: ", 1, 3);

    cout << "\nThang dang ky: "
         << thangHienTai << "/" << namHienTai << "\n";

    cout << "Ngay het han: "
         << soNgayTrongThang << "\n";

    int ngayDangKy = nhapSoNguyen(
        "Nhap ngay bat dau: ",
        1,
        soNgayTrongThang - 1
    );

    int ngayHetHan = soNgayTrongThang;

    unique_ptr<PhuongTien> xe =
        PhuongTienFactory::taoPhuongTien(loai, bienSo);

    unique_ptr<VeThang> the = make_unique<VeThang>(
        "THE-" + bienSo,
        bienSo,
        move(xe),
        ThoiDiem(ngayDangKy, 0, 0),
        ngayHetHan,
        loai
    );

    if (baiXe.dangKyTheThang(move(the))) {
        cout << "Phi dang ky ve thang: "
             << fixed << setprecision(0)
             << GIA_VE_THANG << " dong\n";
    }
}

// CHUC NANG 4: XEM SO DO
void chucNangXemSoDo(BaiXe& baiXe) {
    baiXe.hienThiSoDo();
}

// CHUC NANG 5: DOI BANG GIA
void chucNangDoiBangGia(BaiXe& baiXe) {
    cout << "\n===== DOI BANG GIA =====\n";
    cout << "1. Tinh phi theo gio\n";
    cout << "2. Tinh phi theo luot co dinh\n";
    cout << "3. Tinh phi bac thang\n";

    int chon = nhapSoNguyen("Lua chon: ", 1, 3);

    double gia1, gia2 = 0;

    if (chon == 1) {
        gia1 = nhapSoNguyen(
            "Nhap don gia moi cho 1 gio: ",
            1, 10000000
        );
    }
    else if (chon == 2) {
        gia1 = nhapSoNguyen(
            "Nhap gia moi cho 1 luot: ",
            1, 10000000
        );
    }
    else {
        gia1 = nhapSoNguyen(
            "Nhap gia gio dau tien: ",
            1, 10000000
        );

        gia2 = nhapSoNguyen(
            "Nhap gia moi gio tiep theo: ",
            1, 10000000
        );
    }

    baiXe.doiBangGia(chon, gia1, gia2);
}

// CHUC NANG 6: THONG KE
void chucNangThongKe(BaiXe& baiXe) {
    cout << "\n===== THONG KE =====\n";

    int ngay = nhapSoNguyen(
        "Nhap ngay can thong ke: ",
        1, soNgayTrongThang
    );

    baiXe.thongKe(ngay);
}

// PHAN 3. HAM HIEN THI MENU
void hienThiMenu() {
    cout << "\n";
    cout << "=====================================\n";
    cout << "       CHUONG TRINH QUAN LY BAI XE\n";
    cout << "=====================================\n";

    cout << "1. Xe vao bai\n";
    cout << "2. Xe ra va tinh phi\n";
    cout << "3. Dang ky ve thang\n";
    cout << "4. Xem so do cho do\n";
    cout << "5. Doi bang gia\n";
    cout << "6. Thong ke doanh thu\n";
    cout << "0. Thoat chuong trinh\n";

    cout << "=====================================\n";
}

// PHAN 4. HAM MAIN
int main() {
    cout << "===== THIET LAP THOI GIAN =====\n";

    thangHienTai = nhapSoNguyen(
        "Nhap thang hien tai: ", 1, 12
    );

    namHienTai = nhapSoNguyen(
        "Nhap nam hien tai: ", 1900, 2026
    );

    soNgayTrongThang = tinhSoNgayTrongThang(
        thangHienTai, namHienTai
    );

    cout << "\nThoi gian hien tai: Thang "
         << thangHienTai << "/" << namHienTai << "\n";

    cout << "Thang nay co "
         << soNgayTrongThang << " ngay.\n";

    BaiXe baiXe(50);

    int luaChon;

    do {
        hienThiMenu();

        luaChon = nhapSoNguyen(
            "Nhap lua chon: ", 0, 6
        );

        switch (luaChon) {
            case 1:
                chucNangXeVao(baiXe);
                break;

            case 2:
                chucNangXeRa(baiXe);
                break;

            case 3:
                chucNangDangKyVeThang(baiXe);
                break;

            case 4:
                chucNangXemSoDo(baiXe);
                break;

            case 5:
                chucNangDoiBangGia(baiXe);
                break;

            case 6:
                chucNangThongKe(baiXe);
                break;

            case 0:
                cout << "Da thoat chuong trinh!\n";
                break;
        }

    } while (luaChon != 0);

    return 0;
}