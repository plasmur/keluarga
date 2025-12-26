#ifndef KELUARGA_H
#define KELUARGA_H

#include <string>
using namespace std;

// tipe definisi

enum Gender
{
  LAKI,
  PEREMPUAN
};

struct Anak;
struct Ortu;
struct Hub;

// satu ortu banyak anak (relationship)
struct Hub
{
  Anak *anak;
  Hub *next;
};

struct Ortu
{
  string id;
  string name;
  Gender gender;
  Hub *Hubpertama;
  Ortu *next;
};

struct Anak
{
  string id;
  string name;
  Ortu *Bapak;
  Ortu *Ibu;
  Anak *next;
};

struct ListOrtu
{
  Ortu *first;
};

struct ListAnak
{
  Anak *first;
};

// list simple

void createListOrtu(ListOrtu &LP);
void createListAnak(ListAnak &LC);

Ortu *CariOrtu(ListOrtu LP, const string &id);
Anak *cariAnak(ListAnak LC, const string &id);

Ortu *AlokasiOrtu(const string &id, const string &name, Gender g);
Anak *AlokasiAnak(const string &id, const string &name);
Hub *AlokasiHub(Anak *A);

void MasukanOrtuLast(ListOrtu &LP, Ortu *p);
void MasukanAnakLast(ListAnak &LC, Anak *c);

bool ConnectOrtuAnak(ListOrtu &LP, ListAnak &LC, const string &idOrtu, const string &idAnak, char mode);

bool CutOrtuAnak(Ortu *p, Anak *c);

bool deleteOrtu(ListOrtu &LP, ListAnak &LC, const string &idOrtu);
bool deleteAnak(ListOrtu &LP, ListAnak &LC, const string &idAnak);

void AllAnakDenganOrtu(ListAnak LC);
void allAnakDariOrtu(ListOrtu LP, const string &idOrtu);
void allOrtuDariAnak(ListAnak LC, const string &idAnak);

void OrtuRabbitDanOrtuWhale(ListOrtu LP);

int HitAnakDariOrtu(Ortu *p);
string GenderKeString(Gender g);

#endif