#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>
#include <windows.h>

using namespace std;

// ВЫБЕРИТЕ ВЕРСИЮ (раскомментируйте нужную строку):
#define PUBLIC_VERSION
// #define PRIVATE_VERSION

class Train {
#ifdef PUBLIC_VERSION
public:
#else
private:
#endif
    string dest, num;// пункт назначения, номер поезда
    int dh, dm, th, tm, total, comp, reserv, ah, am; // час и минута отправления// часы и минуты в пути// общие, купейные, плацкартные места// час и минута прибытия (рассчитывается)

    static int cnt;//счетчик обьектов

    void calc() {
        ah = dh + th;//часы прибытия 
        am = dm + tm;//минуты прибытия
        if (am >= 60) { ah += am / 60; am %= 60; }
        if (ah >= 24) ah %= 24;
    }

public:
    Train() : dest(""), num(""), dh(0), dm(0), th(0), tm(0), total(0), comp(0), reserv(0), ah(0), am(0) { cnt++; }//конструктор(вызыв при train t(пустой поезд))

    Train(string d, string n, int dh_, int dm_, int th_, int tm_, int t, int c, int r) {//констурктор с параметрами
#ifdef PUBLIC_VERSION
        dest = d; num = n; dh = dh_; dm = dm_; th = th_; tm = tm_; total = t; comp = c; reserv = r;
#else
        setDest(d); setNum(n); setDH(dh_); setDM(dm_); setTH(th_); setTM(tm_); setTotal(t); setComp(c); setReserv(r);
#endif
        calc(); cnt++;//рассчитываетв время прибытия
    }

    Train(const Train& other) {//констурктор копирования(передача обьекта по назначению)
        dest = other.dest; num = other.num; dh = other.dh; dm = other.dm; th = other.th; tm = other.tm;
        total = other.total; comp = other.comp; reserv = other.reserv; ah = other.ah; am = other.am;
        cnt++;
    }

    ~Train() { cnt--; }//деструктор

#ifndef PUBLIC_VERSION
    void setDest(string d) { if (!d.empty()) dest = d; }
    void setNum(string n) { if (!n.empty()) num = n; }
    void setDH(int h) { if (h >= 0 && h <= 23) { dh = h; calc(); } }
    void setDM(int m) { if (m >= 0 && m <= 59) { dm = m; calc(); } }
    void setTH(int h) { if (h >= 0) { th = h; calc(); } }
    void setTM(int m) { if (m >= 0 && m <= 59) { tm = m; calc(); } }
    void setTotal(int t) { if (t >= 0) total = t; }
    void setComp(int c) { if (c >= 0) comp = c; }
    void setReserv(int r) { if (r >= 0) reserv = r; }
#endif

    string getDest() { return dest; }
    int getDH() { return dh; }
    int getTotal() { return total; }

    void show() {
        cout << "------------------------\n";
        cout << "Поезд №" << num << "\nНазначение: " << dest;
        cout << "\nОтправление: " << setw(2) << setfill('0') << dh << ":" << setw(2) << setfill('0') << dm;
        cout << "  Прибытие: " << setw(2) << setfill('0') << ah << ":" << setw(2) << setfill('0') << am;
        cout << "\nВремя в пути: " << th << "ч " << tm << "м";
        cout << "\nМеста: общих " << total << ", купейных " << comp << ", плацкартных " << reserv << endl;
    }//setw(2) и setfill('0') делают так, чтобы время выводилось как 08:05, а не 8:5

    static int getCnt() { return cnt; }
};

int Train::cnt = 0;

void modify(Train& t, string d, int h) {
    cout << "\n--- modify_object ---\nБыло: " << t.getDest() << ", час: " << t.getDH() << endl;
#ifdef PUBLIC_VERSION
    t.dest = d; t.dh = h; t.calc();
#else
    t.setDest(d); t.setDH(h);
#endif
    cout << "Стало: " << t.getDest() << ", час: " << t.getDH() << endl;
}

void try_modify(Train t, string d, int h) {
    cout << "\n--- try_to_modify_object ---\nБыло в копии: " << t.getDest() << ", час: " << t.getDH() << endl;
#ifdef PUBLIC_VERSION
    t.dest = d; t.dh = h; t.calc();
#else
    t.setDest(d); t.setDH(h);
#endif
    cout << "Стало в копии: " << t.getDest() << ", час: " << t.getDH() << "\n(копия будет удалена)\n";
}

vector<Train> load() {//загрузка из файла
    vector<Train> v;
    ifstream f("trains.txt");
    if (!f.is_open()) {
        ofstream f2("trains.txt");
        f2 << "Москва,001A,8,30,2,15,100,50,50\nСПб,002B,10,0,1,45,0,40,40\nМосква,003C,14,15,3,30,50,60,60\nКазань,004D,9,45,2,0,80,45,45\nМосква,005E,18,20,4,0,30,75,75\n";
        f2.close();
        f.open("trains.txt");
    }
    string line;
    while (getline(f, line)) {
        stringstream ss(line);
        string d, n, dh_, dm_, th_, tm_, tot_, comp_, res_;
        getline(ss, d, ','); getline(ss, n, ','); getline(ss, dh_, ','); getline(ss, dm_, ',');
        getline(ss, th_, ','); getline(ss, tm_, ','); getline(ss, tot_, ','); getline(ss, comp_, ','); getline(ss, res_, ',');
        v.push_back(Train(d, n, stoi(dh_), stoi(dm_), stoi(th_), stoi(tm_), stoi(tot_), stoi(comp_), stoi(res_)));
    }
    return v;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "\n========== ЛАБА №2 ==========\n";
#ifdef PUBLIC_VERSION
    cout << "========== PUBLIC ==========\n";
#else
    cout << "========== PRIVATE ==========\n";
#endif

    // ЧАСТЬ 1: Классическое создание
    cout << "\n*** ЧАСТЬ 1: Стек ***\n";
    vector<Train> v = load();

    cout << "\nИсходный:"; v[0].show();
    modify(v[0], "Владивосток", 23);
    cout << "\nПосле modify:"; v[0].show();
    try_modify(v[0], "Сочи", 5);
    cout << "\nПосле try_modify:"; v[0].show();

    // Задания (исправленный ввод)
    string d;
    int h;
    cout << "\nВведите пункт назначения: ";
    cin >> ws;  // очищает пробелы и переносы строк
    getline(cin, d);
    cout << "Введите час отправления (0-23): ";
    cin >> h;

    cout << "\n=== а) Поезда до пункта '" << d << "' ===" << endl;
    bool found = false;
    for (auto& t : v) {
        if (t.getDest() == d) {
            t.show();
            found = true;
        }
    }
    if (!found) cout << "Поездов не найдено." << endl;

    cout << "\n=== б) Поезда до '" << d << "' после " << h << ":00 ===" << endl;
    found = false;
    for (auto& t : v) {
        if (t.getDest() == d && t.getDH() > h) {
            t.show();
            found = true;
        }
    }
    if (!found) cout << "Поездов не найдено." << endl;

    cout << "\n=== в) Поезда до '" << d << "' с общими местами ===" << endl;
    found = false;
    for (auto& t : v) {
        if (t.getDest() == d && t.getTotal() > 0) {
            t.show();
            found = true;
        }
    }
    if (!found) cout << "Поездов не найдено." << endl;

    cout << "\nСчетчик: " << Train::getCnt() << endl;
    v.clear();
    cout << "После clear: " << Train::getCnt() << endl;

    // ЧАСТЬ 2: Динамическое создание
    cout << "\n*** ЧАСТЬ 2: new/delete ***\n";
    Train* arr[3];
    arr[0] = new Train("Москва", "101A", 8, 30, 2, 15, 100, 50, 50);// создаем в куче
    arr[1] = new Train("СПб", "102B", 10, 0, 1, 45, 30, 40, 40);
    arr[2] = new Train("Москва", "103C", 14, 15, 3, 30, 60, 60, 60);

    for (int i = 0; i < 3; i++) arr[i]->show();
    cout << "\nАктивно: " << Train::getCnt() << endl;
    for (int i = 0; i < 3; i++) delete arr[i];//удаляем
    cout << "После delete: " << Train::getCnt() << endl;

    system("pause");
    return 0;
}