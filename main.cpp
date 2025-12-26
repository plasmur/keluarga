// main.cpp
#include <iostream>
#include "keluarga.h"
using namespace std;

static void menu()
{
  cout << "\n===== DATA KELUARGA (Multi Linked List) =====\n";
  cout << "1.  Tambah data ortu\n";
  cout << "2.  Tambah data anak\n";
  cout << "3.  Tentukan hubungan ortu - anak\n";
  cout << "4.  Hapus data ortu tertentu\n";
  cout << "5.  Hapus data anak tertentu\n";
  cout << "6.  Tampilkan semua anak beserta ortunya\n";
  cout << "7.  Tampilkan anak milik ortu tertentu\n";
  cout << "8.  Tampilkan ortu dari anak tertentu\n";
  cout << "9.  Tampilkan ortu Whale & Rabbit\n";
  cout << "0.  Keluar\n";
  cout << "Pilih: ";
}

int main()
{
  ListOrtu LP;
  ListAnak LC;

  createListOrtu(LP);
  createListAnak(LC);

  int pilih;
  do
  {
    menu();
    cin >> pilih;

    if (pilih == 1)
    {
      string id, nama;
      int g;
      cout << "ID Ortu  : ";
      cin >> id;
      cout << "Nama     : ";
      cin.ignore();
      getline(cin, nama);
      cout << "Gender (0=LAKI, 1=PEREMPUAN): ";
      cin >> g;

      if (CariOrtu(LP, id) != NULL)
      {
        cout << "Gagal: ID ortu sudah ada.\n";
      }
      else
      {
        Gender gender = (g == 0) ? LAKI : PEREMPUAN;
        Ortu *p = AlokasiOrtu(id, nama, gender);
        MasukanOrtuLast(LP, p);
        cout << "Berhasil tambah ortu.\n";
      }
    }
    else if (pilih == 2)
    {
      string id, nama;
      cout << "ID Anak  : ";
      cin >> id;
      cout << "Nama     : ";
      cin.ignore();
      getline(cin, nama);

      if (cariAnak(LC, id) != NULL)
      {
        cout << "Gagal: ID anak sudah ada.\n";
      }
      else
      {
        Anak *c = AlokasiAnak(id, nama);
        MasukanAnakLast(LC, c);
        cout << "Berhasil tambah anak.\n";
      }
    }
    else if (pilih == 3)
    {
      string idOrtu, idAnak;
      char mode;
      cout << "ID Ortu : ";
      cin >> idOrtu;
      cout << "ID Anak : ";
      cin >> idAnak;
      cout << "Hubungan sebagai (A=Bapak / I=Ibu): ";
      cin >> mode;

      bool ok = ConnectOrtuAnak(LP, LC, idOrtu, idAnak, mode);
      if (ok)
        cout << "Hubungan berhasil dibuat.\n";
      else
        cout << "Gagal: cek ID/gender/anak sudah punya bapak/ibu.\n";
    }
    else if (pilih == 4)
    {
      string idOrtu;
      cout << "ID Ortu yang dihapus: ";
      cin >> idOrtu;
      bool ok = deleteOrtu(LP, LC, idOrtu);
      if (ok)
        cout << "Ortu berhasil dihapus.\n";
      else
        cout << "Gagal: ortu tidak ditemukan.\n";
    }
    else if (pilih == 5)
    {
      string idAnak;
      cout << "ID Anak yang dihapus: ";
      cin >> idAnak;
      bool ok = deleteAnak(LP, LC, idAnak);
      if (ok)
        cout << "Anak berhasil dihapus.\n";
      else
        cout << "Gagal: anak tidak ditemukan.\n";
    }
    else if (pilih == 6)
    {
      AllAnakDenganOrtu(LC);
    }
    else if (pilih == 7)
    {
      string idOrtu;
      cout << "ID Ortu: ";
      cin >> idOrtu;
      allAnakDariOrtu(LP, idOrtu);
    }
    else if (pilih == 8)
    {
      string idAnak;
      cout << "ID Anak: ";
      cin >> idAnak;
      allOrtuDariAnak(LC, idAnak);
    }
    else if (pilih == 9)
    {
      OrtuRabbitDanOrtuWhale(LP);
    }
    else if (pilih == 0)
    {
      cout << "Keluar...\n";
    }
    else
    {
      cout << "Pilihan tidak valid.\n";
    }

  } while (pilih != 0);

  return 0;
}