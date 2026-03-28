#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct User {
  string nama, gender;
  float berat, tinggi;
  int umur;
};

struct Makanan {
  string nama, kategori;
  int kalori;
  Makanan() : nama(""), kategori(""), kalori(0) {}
  Makanan(string nama, int kalori, string kategori)
      : nama(nama), kategori(kategori), kalori(kalori) {}
};

bool sudahSarapan = false, sudahSiang = false, sudahMalam = false,
     sudahOlahraga = false;
string rekSarapan, rekSiang, rekMalam, rekOlahraga;
int kalSarapan = 0, kalSiang = 0, kalMalam = 0, kalOlahraga = 0;

void bersihkanLayar() { system("clear || cls"); }

void tungguEnter() {
  cout << "\n  [Tekan Enter untuk kembali...]";
  cin.ignore();
  cin.get();
}

void judulHalaman(const string &judul) {
  cout << "\n  === " << judul << " ===\n\n";
}

bool isAngkaValid(const string &inputStr) {
  if (inputStr.empty())
    return false;
  bool adaTitik = false;
  for (char c : inputStr) {
    if (c == '.') {
      if (adaTitik)
        return false;
      adaTitik = true;
    } else if (!isdigit(c))
      return false;
  }
  return true;
}

int keInt(const string &inputStr) {
  try {
    return stoi(inputStr);
  } catch (...) {
    return 0;
  }
}
float keFloat(const string &inputStr) {
  try {
    return stof(inputStr);
  } catch (...) {
    return 0;
  }
}
string keHurufKecil(string teks) {
  transform(teks.begin(), teks.end(), teks.begin(), ::tolower);
  return teks;
}

float bacaAngka(const string &prompt, bool hanyaBulat = false) {
  string inputStr;
  while (true) {
    cout << prompt;
    cin >> inputStr;
    float nilai = keFloat(inputStr);
    if (isAngkaValid(inputStr) && nilai > 0 &&
        (!hanyaBulat || inputStr.find('.') == string::npos))
      return nilai;
    cout << "  [!] Angka tidak valid.\n";
  }
}

int muatSemuaMakanan(Makanan daftarMakanan[]) {
  ifstream file("makanan.csv");
  if (!file.is_open()) {
    cout << "  [!] File makanan.csv tidak ditemukan.\n";
    return 0;
  }
  string baris;
  int jumlah = 0;
  while (getline(file, baris) && jumlah < 300) {
    if (baris.empty())
      continue;
    if (baris.back() == '\r')
      baris.pop_back();
    stringstream parser(baris);
    string nama, kaloriStr, kategori;
    getline(parser, nama, ',');
    getline(parser, kaloriStr, ',');
    getline(parser, kategori, ',');
    if (!nama.empty()) {
      daftarMakanan[jumlah].nama = nama;
      daftarMakanan[jumlah].kategori = kategori;
      daftarMakanan[jumlah].kalori = keInt(kaloriStr);
      jumlah++;
    }
  }
  return jumlah;
}

int filterKategori(const Makanan sumber[], int jumlahSumber,
                   const string &kategori, Makanan hasil[]) {
  int jumlah = 0;
  for (int i = 0; i < jumlahSumber; i++)
    if (sumber[i].kategori == kategori)
      hasil[jumlah++] = sumber[i];
  return jumlah;
}

enum ModeSorting { TANPA_SORT, KALORI_NAIK, KALORI_TURUN };
void urutkanMakanan(Makanan daftar[], int jumlah, ModeSorting mode) {
  if (mode == TANPA_SORT)
    return;
  for (int i = 0; i < jumlah - 1; i++)
    for (int j = 0; j < jumlah - i - 1; j++)
      if ((mode == KALORI_NAIK ? daftar[j].kalori > daftar[j + 1].kalori
                               : daftar[j].kalori < daftar[j + 1].kalori))
        swap(daftar[j], daftar[j + 1]);
}

int cariMakanan(const Makanan sumber[], int jumlahSumber,
                const string &katakunci, Makanan hasil[]) {
  string katakunciKecil = keHurufKecil(katakunci);
  int jumlah = 0;
  for (int i = 0; i < jumlahSumber; i++)
    if (keHurufKecil(sumber[i].nama).find(katakunciKecil) != string::npos)
      hasil[jumlah++] = sumber[i];
  return jumlah;
}

void tampilkanDaftarMakanan(const Makanan daftar[], int jumlah) {
  if (jumlah == 0) {
    cout << "  (tidak ada data)\n";
    return;
  }
  int lebarNama = 20;
  for (int i = 0; i < jumlah; i++)
    lebarNama = max(lebarNama, (int)daftar[i].nama.size());
  lebarNama = min(lebarNama + 3, 50);
  int lebarTotal = 4 + lebarNama + 10;
  cout << string(lebarTotal, '-') << "\n";
  cout << "  " << left << setw(4) << "No" << setw(lebarNama) << "Nama Makanan"
       << "Kalori\n";
  cout << string(lebarTotal, '-') << "\n";
  for (int i = 0; i < jumlah; i++)
    cout << "  " << left << setw(4) << i + 1 << setw(lebarNama)
         << daftar[i].nama << daftar[i].kalori << " kkal\n";
  cout << string(lebarTotal, '-') << "\n";
}

void simpanDataUser(const User &user) {
  ofstream file("user.csv");
  file << user.nama << "," << user.gender << "," << fixed << setprecision(1)
       << user.berat << "," << user.tinggi << "," << user.umur << "\n";
}

bool muatDataUser(User &user) {
  ifstream file("user.csv");
  if (!file.is_open())
    return false;
  string baris;
  if (!getline(file, baris) || baris.empty())
    return false;
  if (baris.back() == '\r')
    baris.pop_back();
  stringstream parser(baris);
  string nama, gender, berat, tinggi, umur;
  getline(parser, nama, ',');
  getline(parser, gender, ',');
  getline(parser, berat, ',');
  getline(parser, tinggi, ',');
  getline(parser, umur, ',');
  if (nama.empty())
    return false;
  user = {nama, gender, keFloat(berat), keFloat(tinggi), keInt(umur)};
  return true;
}

void hitungBMI(const User &user) {
  bersihkanLayar();
  judulHalaman("KALKULATOR BMI");
  float tinggimMeter = user.tinggi / 100.f;
  float nilaiBMI = user.berat / (tinggimMeter * tinggimMeter);
  const char *statusBMI = nilaiBMI < 18.5f  ? "Kurus"
                          : nilaiBMI < 25.f ? "Normal"
                          : nilaiBMI < 30.f ? "Kelebihan Berat Badan"
                                            : "Obesitas";
  cout << fixed << setprecision(1);
  cout << "  Berat  : " << user.berat << " kg\n"
       << "  Tinggi : " << user.tinggi << " cm\n"
       << "  BMI    : " << nilaiBMI << "\n"
       << "  Status : " << statusBMI << "\n\n"
       << "  Referensi:\n"
       << "    < 18.5    = Kurus\n"
       << "    18.5-24.9 = Normal\n"
       << "    25.0-29.9 = Kelebihan Berat Badan\n"
       << "    >= 30     = Obesitas\n";
  tungguEnter();
}

void perbaruiBerat(User &user) {
  bersihkanLayar();
  judulHalaman("PERBARUI BERAT BADAN");
  cout << "  Berat saat ini: " << fixed << setprecision(1) << user.berat
       << " kg\n";
  user.berat = bacaAngka("  Berat badan baru (kg): ");
  simpanDataUser(user);
  cout << "  [OK] Berat diperbarui menjadi " << fixed << setprecision(1)
       << user.berat << " kg.\n";
  tungguEnter();
}

void rekomendasiMakanan() {
  bersihkanLayar();
  judulHalaman("REKOMENDASI MAKANAN");

  Makanan semuaMakanan[300];
  int jumlahSemua = muatSemuaMakanan(semuaMakanan);
  if (jumlahSemua == 0)
    return;

  Makanan daftarSarapan[100], daftarSiang[100], daftarMalam[100];
  int jumlahSarapan =
      filterKategori(semuaMakanan, jumlahSemua, "sarapan", daftarSarapan);
  int jumlahSiang =
      filterKategori(semuaMakanan, jumlahSemua, "siang", daftarSiang);
  int jumlahMalam =
      filterKategori(semuaMakanan, jumlahSemua, "malam", daftarMalam);
  if (jumlahSarapan == 0 || jumlahSiang == 0 || jumlahMalam == 0) {
    cout << "  [!] Data tidak lengkap di makanan.csv.\n";
    return;
  }

  mt19937 mesinAcak(random_device{}());

  auto pilihManual = [&](Makanan daftar[], int jumlahDaftar,
                         const string &namaSession) -> pair<bool, Makanan> {
    while (true) {
      bersihkanLayar();
      judulHalaman("PILIH " + namaSession);
      cout << "  1. Tampilkan semua\n"
           << "  2. Cari nama\n"
           << "  3. Urutkan kalori rendah ke tinggi\n"
           << "  4. Urutkan kalori tinggi ke rendah\n"
           << "  0. Batal\n"
           << "  Pilih mode: ";
      string modeTampil;
      cin >> modeTampil;
      cin.ignore();

      if (modeTampil == "0")
        return {false, Makanan()};

      Makanan hasilFilter[100];
      int jumlahHasil = jumlahDaftar;
      for (int i = 0; i < jumlahDaftar; i++)
        hasilFilter[i] = daftar[i];

      if (modeTampil == "2") {
        cout << "  Kata kunci: ";
        string katakunci;
        getline(cin, katakunci);
        jumlahHasil = cariMakanan(daftar, jumlahDaftar, katakunci, hasilFilter);
        if (jumlahHasil == 0) {
          cout << "  Tidak ditemukan, coba lagi.\n";
          continue;
        }
      } else if (modeTampil == "3")
        urutkanMakanan(hasilFilter, jumlahHasil, KALORI_NAIK);
      else if (modeTampil == "4")
        urutkanMakanan(hasilFilter, jumlahHasil, KALORI_TURUN);
      else if (modeTampil != "1") {
        cout << "  [!] Pilihan tidak valid.\n";
        continue;
      }

      tampilkanDaftarMakanan(hasilFilter, jumlahHasil);
      cout << "  Pilih nomor (0=ulangi): ";
      string inputNomor;
      cin >> inputNomor;
      int nomorDipilih = keInt(inputNomor);
      if (nomorDipilih > 0 && nomorDipilih <= jumlahHasil)
        return {true, hasilFilter[nomorDipilih - 1]};
    }
  };

  auto simpanRekomendasi = [&](const Makanan &makananSarapan,
                               const Makanan &makananSiang,
                               const Makanan &makananMalam) {
    rekSarapan = makananSarapan.nama;
    kalSarapan = makananSarapan.kalori;
    rekSiang = makananSiang.nama;
    kalSiang = makananSiang.kalori;
    rekMalam = makananMalam.nama;
    kalMalam = makananMalam.kalori;
    sudahSarapan = sudahSiang = sudahMalam = false;
    cout << "\n  Menu yang dipilih:\n"
         << left << "  " << setw(14) << "Sarapan"
         << ": " << setw(26) << makananSarapan.nama << makananSarapan.kalori
         << " kkal\n"
         << "  " << setw(14) << "Makan Siang"
         << ": " << setw(26) << makananSiang.nama << makananSiang.kalori
         << " kkal\n"
         << "  " << setw(14) << "Makan Malam"
         << ": " << setw(26) << makananMalam.nama << makananMalam.kalori
         << " kkal\n"
         << "  Total: "
         << makananSarapan.kalori + makananSiang.kalori + makananMalam.kalori
         << " kkal\n  [OK] Rekomendasi disimpan.\n";
  };

  string modePilih;
  while (true) {
    cout << "  Mode rekomendasi:\n"
         << "  1. Otomatis (acak dari daftar)\n"
         << "  2. Manual   (pilih sendiri)\n"
         << "  Pilih: ";
    cin >> modePilih;
    if (modePilih == "1" || modePilih == "2")
      break;
    cout << "  [!] Pilih 1 atau 2.\n";
  }

  if (modePilih == "2") {
    auto [berhasilSarapan, makananSarapan] =
        pilihManual(daftarSarapan, jumlahSarapan, "SARAPAN");
    if (!berhasilSarapan)
      return;
    auto [berhasilSiang, makananSiang] =
        pilihManual(daftarSiang, jumlahSiang, "MAKAN SIANG");
    if (!berhasilSiang)
      return;
    auto [berhasilMalam, makananMalam] =
        pilihManual(daftarMalam, jumlahMalam, "MAKAN MALAM");
    if (!berhasilMalam)
      return;
    simpanRekomendasi(makananSarapan, makananSiang, makananMalam);
  } else {
    bersihkanLayar();
    judulHalaman("REKOMENDASI MAKANAN");
    while (true) {
      Makanan makananSarapan = daftarSarapan[mesinAcak() % jumlahSarapan];
      Makanan makananSiang = daftarSiang[mesinAcak() % jumlahSiang];
      Makanan makananMalam = daftarMalam[mesinAcak() % jumlahMalam];
      cout << left << "  " << setw(14) << "Sarapan"
           << ": " << setw(26) << makananSarapan.nama << makananSarapan.kalori
           << " kkal\n"
           << "  " << setw(14) << "Makan Siang"
           << ": " << setw(26) << makananSiang.nama << makananSiang.kalori
           << " kkal\n"
           << "  " << setw(14) << "Makan Malam"
           << ": " << setw(26) << makananMalam.nama << makananMalam.kalori
           << " kkal\n"
           << "  Total: "
           << makananSarapan.kalori + makananSiang.kalori + makananMalam.kalori
           << " kkal\n\n  Setuju? (y=ya / n=acak lagi / c=ganti ke manual): ";
      string jawaban;
      cin >> jawaban;
      if (jawaban == "y" || jawaban == "Y") {
        simpanRekomendasi(makananSarapan, makananSiang, makananMalam);
        break;
      } else if (jawaban == "c" || jawaban == "C") {
        auto [berhasilSarapan, pilihanSarapan] =
            pilihManual(daftarSarapan, jumlahSarapan, "SARAPAN");
        if (!berhasilSarapan)
          return;
        auto [berhasilSiang, pilihanSiang] =
            pilihManual(daftarSiang, jumlahSiang, "MAKAN SIANG");
        if (!berhasilSiang)
          return;
        auto [berhasilMalam, pilihanMalam] =
            pilihManual(daftarMalam, jumlahMalam, "MAKAN MALAM");
        if (!berhasilMalam)
          return;
        simpanRekomendasi(pilihanSarapan, pilihanSiang, pilihanMalam);
        break;
      } else {
        bersihkanLayar();
        judulHalaman("REKOMENDASI MAKANAN");
        cout << "  Oke, acak lagi...\n\n";
      }
    }
  }
}

void rekomendasiOlahraga() {
  bersihkanLayar();
  judulHalaman("REKOMENDASI OLAHRAGA");
  static const vector<pair<string, int>> daftarOlahraga = {
      {"Lari 30 menit", 300},      {"Jalan Kaki 45 menit", 150},
      {"Bersepeda 30 menit", 250}, {"Renang 30 menit", 350},
      {"Push-up & Sit-up", 200},   {"Yoga 45 menit", 180},
      {"Skipping 20 menit", 220},  {"Badminton 30 menit", 270},
  };
  mt19937 mesinAcak(random_device{}());
  while (true) {
    auto olahragaTerpilih = daftarOlahraga[mesinAcak() % daftarOlahraga.size()];
    cout << "  Olahraga       : " << olahragaTerpilih.first << "\n"
         << "  Kalori terbakar: ~" << olahragaTerpilih.second << " kkal\n"
         << "\n  Setuju? (y=ya / n=rekomendasi lain): ";
    string jawaban;
    cin >> jawaban;
    if (jawaban == "y" || jawaban == "Y") {
      rekOlahraga = olahragaTerpilih.first;
      kalOlahraga = olahragaTerpilih.second;
      sudahOlahraga = false;
      cout << "  [OK] Rekomendasi olahraga disimpan.\n";
      break;
    }
    bersihkanLayar();
    judulHalaman("REKOMENDASI OLAHRAGA");
    cout << "  Oke, coba rekomendasi lain...\n\n";
  }
}

void checklistHarian(User &user) {
  if (rekSarapan.empty() && rekOlahraga.empty()) {
    bersihkanLayar();
    judulHalaman("CHECKLIST HARIAN");
    cout << "  Belum ada rekomendasi.\n"
         << "  Gunakan menu Rekomendasi Makanan dan Olahraga dulu.\n";
    tungguEnter();
    return;
  }

  auto statusCentang = [](bool sudahSelesai) -> string {
    return sudahSelesai ? "[X]" : "[ ]";
  };

  float nilaiBMR =
      (user.gender == "l")
          ? 10.f * user.berat + 6.25f * user.tinggi - 5.f * user.umur + 5.f
          : 10.f * user.berat + 6.25f * user.tinggi - 5.f * user.umur - 161.f;

  auto hitungKaloriNetto = [&]() -> int {
    return (sudahSarapan ? kalSarapan : 0) + (sudahSiang ? kalSiang : 0) +
           (sudahMalam ? kalMalam : 0) - (sudahOlahraga ? kalOlahraga : 0);
  };

  struct ItemChecklist {
    bool &sudahSelesai;
    bool tersedia;
    const char *namaItem;
  };

  float beratAwal = user.berat;

  while (true) {
    bersihkanLayar();
    judulHalaman("CHECKLIST HARIAN");

    cout << "  MAKANAN:\n";
    if (!rekSarapan.empty()) {
      cout << "    1. " << statusCentang(sudahSarapan)
           << " Sarapan     : " << left << setw(24) << rekSarapan << " ("
           << kalSarapan << " kkal)\n"
           << "    2. " << statusCentang(sudahSiang)
           << " Makan Siang : " << left << setw(24) << rekSiang << " ("
           << kalSiang << " kkal)\n"
           << "    3. " << statusCentang(sudahMalam)
           << " Makan Malam : " << left << setw(24) << rekMalam << " ("
           << kalMalam << " kkal)\n";
    } else
      cout << "    (belum ada rekomendasi makanan)\n";

    cout << "  OLAHRAGA:\n";
    if (!rekOlahraga.empty())
      cout << "    4. " << statusCentang(sudahOlahraga)
           << " Olahraga    : " << left << setw(24) << rekOlahraga << " (-"
           << kalOlahraga << " kkal)\n";
    else
      cout << "    (belum ada rekomendasi olahraga)\n";

    int kaloriNetto = hitungKaloriNetto();
    int selisihKalori = kaloriNetto - (int)nilaiBMR;
    int totalKaloriMasuk = (sudahSarapan ? kalSarapan : 0) +
                           (sudahSiang ? kalSiang : 0) +
                           (sudahMalam ? kalMalam : 0);
    cout << "\n  Kalori masuk    : " << totalKaloriMasuk << " kkal\n"
         << "  Kalori terbakar : " << (sudahOlahraga ? kalOlahraga : 0)
         << " kkal\n"
         << "  Kalori netto    : " << kaloriNetto << " kkal\n"
         << "  BMR harian      : " << (int)nilaiBMR << " kkal\n";
    if (selisihKalori < 0)
      cout << "  Defisit " << abs(selisihKalori) << " kkal -> perkiraan turun "
           << fixed << setprecision(3) << abs(selisihKalori) / 7700.f
           << " kg\n";
    else if (selisihKalori > 0)
      cout << "  Surplus +" << selisihKalori << " kkal -> perkiraan naik "
           << fixed << setprecision(3) << selisihKalori / 7700.f << " kg\n";
    else
      cout << "  Kalori seimbang.\n";

    int jumlahSelesai = (int)sudahSarapan + (int)sudahSiang + (int)sudahMalam +
                        (int)sudahOlahraga;
    int jumlahItem =
        (!rekSarapan.empty() ? 3 : 0) + (!rekOlahraga.empty() ? 1 : 0);
    cout << "  Progress: " << jumlahSelesai << "/" << jumlahItem
         << " selesai\n\n";
    cout << "  Pilih nomor untuk tandai selesai (0=kembali): ";
    string inputPilihan;
    cin >> inputPilihan;
    int pilihan = keInt(inputPilihan);

    if (pilihan == 0) {
      float deltaKg = (hitungKaloriNetto() - (int)nilaiBMR) / 7700.f;
      float beratBaru = beratAwal + deltaKg;
      if (beratBaru > 0 && beratBaru < 300) {
        float selisihBerat = beratBaru - beratAwal;
        user.berat = beratBaru;
        simpanDataUser(user);
        cout << fixed << setprecision(3);
        if (selisihBerat < 0)
          cout << "  Berat diperbarui: " << user.berat << " kg (turun "
               << abs(selisihBerat) << " kg)\n";
        else if (selisihBerat > 0)
          cout << "  Berat diperbarui: " << user.berat << " kg (naik "
               << selisihBerat << " kg)\n";
      }
      break;
    }

    ItemChecklist daftarItem[] = {
        {sudahSarapan, !rekSarapan.empty(), "Sarapan"},
        {sudahSiang, !rekSiang.empty(), "Makan Siang"},
        {sudahMalam, !rekMalam.empty(), "Makan Malam"},
        {sudahOlahraga, !rekOlahraga.empty(), "Olahraga"},
    };

    if (pilihan >= 1 && pilihan <= 4 && daftarItem[pilihan - 1].tersedia &&
        !daftarItem[pilihan - 1].sudahSelesai) {
      daftarItem[pilihan - 1].sudahSelesai = true;
      cout << "  [OK] " << daftarItem[pilihan - 1].namaItem
           << " ditandai selesai.\n";
    } else {
      cout << "  [!] Pilihan tidak valid atau sudah tercek.\n";
    }
  }
}

User inputProfil() {
  User user;
  string inputStr;
  cout << "  Nama           : ";
  if (cin.peek() == '\n')
    cin.ignore();
  getline(cin, user.nama);
  while (true) {
    cout << "  Gender (L/P)   : ";
    cin >> inputStr;
    if (inputStr == "L" || inputStr == "l" || inputStr == "P" ||
        inputStr == "p") {
      user.gender = (inputStr == "L" || inputStr == "l") ? "l" : "p";
      break;
    }
    cout << "  [!] Masukkan L atau P.\n";
  }
  user.berat = bacaAngka("  Berat (kg)     : ");
  user.tinggi = bacaAngka("  Tinggi (cm)    : ");
  user.umur = (int)bacaAngka("  Umur (tahun)   : ", true);
  simpanDataUser(user);
  cout << "  [OK] Profil disimpan.\n";
  return user;
}

int main() {
  bersihkanLayar();
  cout << "  HEALTH TRACKER - Menu Sehat Harian\n\n";

  User user;
  if (!muatDataUser(user)) {
    cout << "  Belum ada profil. Mari buat profil dulu.\n\n";
    user = inputProfil();
  } else {
    cout << "  Selamat datang, " << user.nama << "! (berat: " << fixed
         << setprecision(1) << user.berat << " kg)\n";
  }

  while (true) {
    bersihkanLayar();
    judulHalaman("MENU UTAMA");
    cout << "  1. Hitung BMI\n"
         << "  2. Perbarui Berat Badan\n"
         << "  3. Rekomendasi Makanan\n"
         << "  4. Rekomendasi Olahraga\n"
         << "  5. Checklist Harian\n"
         << "  6. Edit Profil\n"
         << "  0. Keluar\n\n"
         << "  Pilih: ";
    string pilihanMenu;
    cin >> pilihanMenu;

    if (pilihanMenu == "1")
      hitungBMI(user);
    else if (pilihanMenu == "2")
      perbaruiBerat(user);
    else if (pilihanMenu == "3")
      rekomendasiMakanan();
    else if (pilihanMenu == "4")
      rekomendasiOlahraga();
    else if (pilihanMenu == "5")
      checklistHarian(user);
    else if (pilihanMenu == "6") {
      bersihkanLayar();
      judulHalaman("EDIT PROFIL");
      user = inputProfil();
    } else if (pilihanMenu == "0") {
      cout << "  Sampai jumpa, " << user.nama << "!\n";
      break;
    } else
      cout << "  [!] Pilihan tidak valid.\n";
  }
  return 0;
}
