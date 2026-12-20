#include "../include/BaiXe.h"
#include <iostream>
#include <iomanip>
#include <utility>

using namespace std;

const double GIA_VE_THANG = 200000;

// PhienGui
PhienGui::PhienGui(
    ThoiDiem v,
    ThoiDiem r,
    int s,
    double t
)
    : vao(v), ra(r), soCho(s), tien(t) {
}

// Khoi tao BaiXe
BaiXe::BaiXe(int soCho) : demMaVe(1) {
    for (int i = 1; i <= soCho; i++) {
        danhSachCho.push_back(
            make_unique<ChoDo>(i)
        );
    }

    bangGia = make_shared<GiaTheoGio>();
}

BaiXe::~BaiXe() {
}

shared_ptr<const BangGia> BaiXe::getBangGiaHienTai() const {
    return bangGia;
}

// Tao ma ve
string BaiXe::taoMaVe() {
    string ma = "V";

    if (demMaVe < 10) {
        ma += "00";
    }
    else if (demMaVe < 100) {
        ma += "0";
    }

    ma += to_string(demMaVe);
    return ma;
}

// Dem so o trong
int BaiXe::soChoTrong() const {
    int dem = 0;

    for (const auto& cho : danhSachCho) {
        if (cho->conTrong()) {
            dem++;
        }
    }

    return dem;
}

// Tim the thang theo bien so va ngay
VeThang* BaiXe::timTheThang(
    const string& bs,
    int ngay
) {
    for (auto& the : danhSachTheThang) {
        if (the->getBienSo() == bs &&
            ngay >= the->getThoiDiemVao().getNgay() &&
            ngay <= the->getNgayHetHan()) {
            return the.get();
        }
    }

    return nullptr;
}

// Dang ky the thang
bool BaiXe::dangKyTheThang(unique_ptr<VeThang> the) {
    for (const auto& p : danhSachTheThang) {
        if (p->getBienSo() == the->getBienSo()) {
            cout << "Loi: Bien so nay da duoc dang ky cho "
                 << p->getXe()->loaiXe() << "!\n";
            return false;
        }
    }

    // Luu doanh thu ve thang
    int ngayDangKy = the->getThoiDiemVao().getNgay();

    doanhThuVeThang.push_back(
        {ngayDangKy, GIA_VE_THANG}
    );

    danhSachTheThang.push_back(move(the));

    cout << "Dang ky the thang thanh cong!\n";
    return true;
}

// Kiem tra va cho xe vao bai
bool BaiXe::xeVao(unique_ptr<Ve> ve) {
    if (ve == nullptr || ve->getXe() == nullptr) {
        cout << "Loi: Thong tin xe khong hop le!\n";
        return false;
    }

    // Kiem tra trung bien so
    for (const auto& veDangGui : danhSachVe) {
        if (veDangGui->getBienSo() == ve->getBienSo()) {
            cout << "Loi: Xe co bien so nay dang o trong bai!\n";
            return false;
        }
    }

    // Kiem tra so cho trong
    int kichThuoc = ve->getXe()->kichThuocChiem();

    if (soChoTrong() < kichThuoc) {
        cout << "Bai xe khong du cho trong!\n";
        return false;
    }

    // Chi tao ma ve khi xe da du dieu kien vao bai
    string ma = taoMaVe();
    ve->setMaVe(ma);

    int daDat = 0;

    for (auto& cho : danhSachCho) {
        if (cho->conTrong() && daDat < kichThuoc) {
            cho->datCho(ma);
            daDat++;
        }
    }

    cout << "\nXe vao bai thanh cong!\n";
    cout << "Ma ve: " << ma << "\n";
    cout << "Bien so: " << ve->getBienSo() << "\n";
    cout << "So o chiem: " << kichThuoc << "\n";

    danhSachVe.push_back(move(ve));

    // Chi tang ma sau khi xe vao thanh cong
    demMaVe++;

    return true;
}

// Xe ra va tinh tien
bool BaiXe::xeRa(
    const string& maVe,
    ThoiDiem thoiDiemRa
) {
    for (int i = 0; i < (int)danhSachVe.size(); i++) {
        if (danhSachVe[i]->getMaVe() == maVe) {
            Ve* ve = danhSachVe[i].get();

            ThoiDiem vao = ve->getThoiDiemVao();

            if (thoiDiemRa < vao) {
                cout << "Loi: Thoi diem ra truoc thoi diem vao!\n";
                return false;
            }

            long long soPhut = thoiDiemRa - vao;

            double tien = ve->tinhPhi(*bangGia, soPhut);

            int soCho = ve->getXe()->kichThuocChiem();
            string bienSo = ve->getBienSo();

            // Giai phong cac o thuoc ma ve
            for (auto& cho : danhSachCho) {
                if (cho->getMaVe() == maVe) {
                    cho->giaiPhong();
                }
            }

            // Luu lich su
            lichSu.push_back(
                PhienGui(vao, thoiDiemRa, soCho, tien)
            );

            cout << "\n===== HOA DON GUI XE =====\n";
            cout << "Ma ve: " << maVe << "\n";
            cout << "Bien so: " << bienSo << "\n";
            cout << "Thoi gian gui: "
                 << soPhut / 60 << " gio "
                 << soPhut % 60 << " phut\n";

            cout << "Bang gia: "
                 << ve->getTenBangGiaLucVao() << "\n";

            cout << "So tien: "
                 << fixed << setprecision(0)
                 << tien << " dong\n";

            cout << "Xe da ra khoi bai!\n";

            danhSachVe.erase(danhSachVe.begin() + i);
            return true;
        }
    }

    cout << "Khong tim thay ma ve dang hoat dong!\n";
    return false;
}

// Hien thi so do bai xe
void BaiXe::hienThiSoDo() const {
    cout << "\n===== SO DO BAI XE =====\n";

    for (int i = 0; i < (int)danhSachCho.size(); i++) {
        danhSachCho[i]->hienThi();

        if ((i + 1) % 5 == 0) {
            cout << "\n";
        }
    }

    cout << "\nO: Trong | X: Dang su dung\n";

    cout << "So cho trong: "
         << soChoTrong() << "/"
         << danhSachCho.size() << "\n";
}

// Thay doi bang gia
void BaiXe::doiBangGia(
    int loai,
    double gia1,
    double gia2
) {
    if (loai == 1) {
        bangGia = make_shared<GiaTheoGio>(gia1);
    }
    else if (loai == 2) {
        bangGia = make_shared<GiaTheoLuot>(gia1);
    }
    else if (loai == 3) {
        bangGia = make_shared<GiaBacThang>(gia1, gia2);
    }

    cout << "Da doi bang gia thanh: "
         << bangGia->tenBangGia() << "\n";
}

// Thong ke doanh thu va muc do su dung
void BaiXe::thongKe(int ngay) const {
    double doanhThu = 0;

    // Doanh thu tu xe gui theo luot
    for (const auto& p : lichSu) {
        if (p.ra.getNgay() == ngay) {
            doanhThu += p.tien;
        }
    }

    // Doanh thu tu dang ky ve thang
    for (const auto& p : doanhThuVeThang) {
        if (p.first == ngay) {
            doanhThu += p.second;
        }
    }

    cout << "\n===== THONG KE NGAY "
         << ngay << " =====\n";

    cout << "Doanh thu: "
         << fixed << setprecision(0)
         << doanhThu << " dong\n";

    cout << "\nMUC DO SU DUNG BAI XE THEO GIO\n";
    cout << "(So o chiem trung binh trong gio, "
         << "tinh tu cac luot xe da hoan tat)\n";

    for (int gio = 0; gio < 24; gio++) {
        long long tongPhutO = 0;

        long long batDauGio =
            (long long)ngay * 1440 + gio * 60;

        long long ketThucGio = batDauGio + 60;

        for (const auto& p : lichSu) {
            long long batDau = p.vao.doiRaPhut();
            long long ketThuc = p.ra.doiRaPhut();

            long long dau = batDau;

            if (dau < batDauGio) {
                dau = batDauGio;
            }

            long long cuoi = ketThuc;

            if (cuoi > ketThucGio) {
                cuoi = ketThucGio;
            }

            if (cuoi > dau) {
                tongPhutO += (cuoi - dau) * p.soCho;
            }
        }

        double trungBinh = tongPhutO / 60.0;

        cout << setw(2) << setfill('0')
             << gio << ":00 - "
             << setw(2) << gio << ":59"
             << setfill(' ')
             << " | "
             << fixed << setprecision(2)
             << trungBinh << " o\n";
    }
}

string BaiXe::getTenBangGia() const {
    return bangGia->tenBangGia();
}