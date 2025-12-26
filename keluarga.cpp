// keluarga.cpp
#include "keluarga.h"
#include <iostream>
using namespace std;

// =========================
// BASIC LIST OPS
// =========================
void createListOrtu(ListOrtu &LP) { LP.first = NULL; }
void createListAnak(ListAnak &LC) { LC.first = NULL; }

string GenderKeString(Gender g)
{
  return (g == LAKI) ? "Laki-laki" : "Perempuan";
}

Ortu *CariOrtu(ListOrtu LP, const string &id)
{
  Ortu *p = LP.first;
  while (p != NULL)
  {
    if (p->id == id)
      return p;
    p = p->next;
  }
  return NULL;
}

Anak *cariAnak(ListAnak LC, const string &id)
{
  Anak *c = LC.first;
  while (c != NULL)
  {
    if (c->id == id)
      return c;
    c = c->next;
  }
  return NULL;
}

Ortu *AlokasiOrtu(const string &id, const string &name, Gender g)
{
  Ortu *p = new Ortu;
  p->id = id;
  p->name = name;
  p->gender = g;
  p->Hubpertama = NULL;
  p->next = NULL;
  return p;
}

Anak *AlokasiAnak(const string &id, const string &name)
{
  Anak *c = new Anak;
  c->id = id;
  c->name = name;
  c->Bapak = NULL;
  c->Ibu = NULL;
  c->next = NULL;
  return c;
}

Hub *AlokasiHub(Anak *A)
{
  Hub *h = new Hub;
  h->anak = A;
  h->next = NULL;
  return h;
}

void MasukanOrtuLast(ListOrtu &LP, Ortu *p)
{
  if (LP.first == NULL)
  {
    LP.first = p;
  }
  else
  {
    Ortu *q = LP.first;
    while (q->next != NULL)
      q = q->next;
    q->next = p;
  }
}

void MasukanAnakLast(ListAnak &LC, Anak *c)
{
  if (LC.first == NULL)
  {
    LC.first = c;
  }
  else
  {
    Anak *q = LC.first;
    while (q->next != NULL)
      q = q->next;
    q->next = c;
  }
}

// =========================
// HELPERS
// =========================
static bool ortuSudahPunyaAnak(Ortu *p, Anak *c)
{
  Hub *h = p->Hubpertama;
  while (h != NULL)
  {
    if (h->anak == c)
      return true;
    h = h->next;
  }
  return false;
}

int HitAnakDariOrtu(Ortu *p)
{
  int cnt = 0;
  Hub *h = p->Hubpertama;
  while (h != NULL)
  {
    cnt++;
    h = h->next;
  }
  return cnt;
}

// =========================
// RELATION OPS
// =========================
bool ConnectOrtuAnak(ListOrtu &LP, ListAnak &LC,
                     const string &idOrtu, const string &idAnak,
                     char mode)
{
  Ortu *p = CariOrtu(LP, idOrtu);
  Anak *c = cariAnak(LC, idAnak);

  if (p == NULL || c == NULL)
    return false;

  // mode A = Bapak, I = Ibu
  if (mode == 'A' || mode == 'a')
  {
    if (p->gender != LAKI)
      return false;
    if (c->Bapak != NULL && c->Bapak != p)
      return false;
    c->Bapak = p;
  }
  else if (mode == 'I' || mode == 'i')
  {
    if (p->gender != PEREMPUAN)
      return false;
    if (c->Ibu != NULL && c->Ibu != p)
      return false;
    c->Ibu = p;
  }
  else
  {
    return false;
  }

  // cegah duplikat hub
  if (!ortuSudahPunyaAnak(p, c))
  {
    Hub *h = AlokasiHub(c);
    h->next = p->Hubpertama;
    p->Hubpertama = h;
  }

  return true;
}

bool CutOrtuAnak(Ortu *p, Anak *c)
{
  if (p == NULL || c == NULL)
    return false;

  Hub *prev = NULL;
  Hub *cur = p->Hubpertama;

  while (cur != NULL && cur->anak != c)
  {
    prev = cur;
    cur = cur->next;
  }
  if (cur == NULL)
    return false;

  if (prev == NULL)
    p->Hubpertama = cur->next;
  else
    prev->next = cur->next;

  delete cur;
  return true;
}

// =========================
// DELETE OPS
// =========================
static void bersihkanHubOrtuDanUpdatePointerAnak(Ortu *p)
{
  Hub *h = p->Hubpertama;
  while (h != NULL)
  {
    Anak *a = h->anak;

    if (a->Bapak == p)
      a->Bapak = NULL;
    if (a->Ibu == p)
      a->Ibu = NULL;

    Hub *del = h;
    h = h->next;
    delete del;
  }
  p->Hubpertama = NULL;
}

bool deleteOrtu(ListOrtu &LP, ListAnak &LC, const string &idOrtu)
{
  (void)LC; // tidak dipakai langsung

  Ortu *prev = NULL;
  Ortu *cur = LP.first;

  while (cur != NULL && cur->id != idOrtu)
  {
    prev = cur;
    cur = cur->next;
  }
  if (cur == NULL)
    return false;

  bersihkanHubOrtuDanUpdatePointerAnak(cur);

  if (prev == NULL)
    LP.first = cur->next;
  else
    prev->next = cur->next;

  delete cur;
  return true;
}

bool deleteAnak(ListOrtu &LP, ListAnak &LC, const string &idAnak)
{
  (void)LP;

  Anak *prev = NULL;
  Anak *cur = LC.first;

  while (cur != NULL && cur->id != idAnak)
  {
    prev = cur;
    cur = cur->next;
  }
  if (cur == NULL)
    return false;

  if (cur->Bapak != NULL)
    CutOrtuAnak(cur->Bapak, cur);
  if (cur->Ibu != NULL)
    CutOrtuAnak(cur->Ibu, cur);

  cur->Bapak = NULL;
  cur->Ibu = NULL;

  if (prev == NULL)
    LC.first = cur->next;
  else
    prev->next = cur->next;

  delete cur;
  return true;
}

// =========================
// DISPLAY OPS
// =========================
void AllAnakDenganOrtu(ListAnak LC)
{
  if (LC.first == NULL)
  {
    cout << "Belum ada data anak.\n";
    return;
  }

  Anak *a = LC.first;
  while (a != NULL)
  {
    cout << "- Anak [" << a->id << "] " << a->name << "\n";
    cout << "  Bapak: " << (a->Bapak ? a->Bapak->name + " (" + a->Bapak->id + ")" : "-") << "\n";
    cout << "  Ibu  : " << (a->Ibu ? a->Ibu->name + " (" + a->Ibu->id + ")" : "-") << "\n";
    a = a->next;
  }
}

void allAnakDariOrtu(ListOrtu LP, const string &idOrtu)
{
  Ortu *p = CariOrtu(LP, idOrtu);
  if (p == NULL)
  {
    cout << "Ortu tidak ditemukan.\n";
    return;
  }

  cout << "Ortu [" << p->id << "] " << p->name
       << " (" << GenderKeString(p->gender) << ")\n";

  if (p->Hubpertama == NULL)
  {
    cout << "Belum punya anak.\n";
    return;
  }

  Hub *h = p->Hubpertama;
  while (h != NULL)
  {
    cout << "- Anak [" << h->anak->id << "] " << h->anak->name << "\n";
    h = h->next;
  }
}

void allOrtuDariAnak(ListAnak LC, const string &idAnak)
{
  Anak *a = cariAnak(LC, idAnak);
  if (a == NULL)
  {
    cout << "Anak tidak ditemukan.\n";
    return;
  }

  cout << "Anak [" << a->id << "] " << a->name << "\n";
  cout << "Bapak: " << (a->Bapak ? a->Bapak->name + " (" + a->Bapak->id + ")" : "-") << "\n";
  cout << "Ibu  : " << (a->Ibu ? a->Ibu->name + " (" + a->Ibu->id + ")" : "-") << "\n";
}

void OrtuRabbitDanOrtuWhale(ListOrtu LP)
{
  if (LP.first == NULL)
  {
    cout << "Belum ada data ortu.\n";
    return;
  }

  Ortu *p = LP.first;
  Ortu *rabbit = p; // paling sedikit
  Ortu *whale = p;  // paling banyak

  int maxCnt = HitAnakDariOrtu(p);
  int minCnt = maxCnt;

  p = p->next;
  while (p != NULL)
  {
    int cnt = HitAnakDariOrtu(p);
    if (cnt > maxCnt)
    {
      maxCnt = cnt;
      whale = p;
    }
    if (cnt < minCnt)
    {
      minCnt = cnt;
      rabbit = p;
    }
    p = p->next;
  }

  cout << "Ortu Whale (anak TERBANYAK):\n";
  cout << "- [" << whale->id << "] " << whale->name
       << " (" << GenderKeString(whale->gender) << ") -> " << maxCnt << " anak\n";

  cout << "Ortu Rabbit (anak TERSEDIKIT):\n";
  cout << "- [" << rabbit->id << "] " << rabbit->name
       << " (" << GenderKeString(rabbit->gender) << ") -> " << minCnt << " anak\n";
}