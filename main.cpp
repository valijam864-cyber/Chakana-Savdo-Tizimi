/*
 * CHAKANA SAVDO KORXONASI
 * Buyurtmalarni qabul qilish, hisobga olish va nazorat qilish dasturi
 * C++ | OOP | File I/O | STL
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <limits>
#include <climits>
#include <map>
#include <cstdlib>
#include <cctype>

using namespace std;

// ==================== RANGLAR ====================
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

// ==================== YORDAMCHI FUNKSIYALAR ====================
void ekranniTozala() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

string hozirgiVaqt() {
    time_t t = time(nullptr);
    char buf[20];
    strftime(buf, sizeof(buf), "%d.%m.%Y %H:%M", localtime(&t));
    return string(buf);
}

string hozirgiSana() {
    time_t t = time(nullptr);
    char buf[11];
    strftime(buf, sizeof(buf), "%d.%m.%Y", localtime(&t));
    return string(buf);
}

void chiziq(char c = '-', int n = 60) {
    cout << string(n, c) << endl;
}

void sarlavha(const string& text) {
    chiziq('=');
    int padding = (60 - text.size()) / 2;
    cout << BOLD << CYAN << string(padding, ' ') << text << RESET << endl;
    chiziq('=');
}

void inputTozala() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int xavfsizInt(const string& xabar, int min_val = 0, int max_val = INT_MAX) {
    int val;
    while (true) {
        cout << xabar;
        if (cin >> val && val >= min_val && val <= max_val) {
            inputTozala();
            return val;
        }
        cout << RED << "  Xato! " << min_val << " - " << max_val << " oralig'ida son kiriting.\n" << RESET;
        cin.clear();
        inputTozala();
    }
}

double xavfsizDouble(const string& xabar, double min_val = 0.0) {
    double val;
    while (true) {
        cout << xabar;
        if (cin >> val && val >= min_val) {
            inputTozala();
            return val;
        }
        cout << RED << "  Xato! Musbat son kiriting.\n" << RESET;
        cin.clear();
        inputTozala();
    }
}

class Mahsulot {
public:
    int id;
    string nomi;
    string kategoriya;
    double narxi;
    int zaxira;
    string olchovBirligi;

    Mahsulot() : id(0), narxi(0), zaxira(0) {}
    Mahsulot(int id, string nom, string kat, double narx, int zax, string olchov)
        : id(id), nomi(nom), kategoriya(kat), narxi(narx), zaxira(zax), olchovBirligi(olchov) {}

    string faylgaYoz() const {
        return to_string(id) + "|" + nomi + "|" + kategoriya + "|" +
               to_string(narxi) + "|" + to_string(zaxira) + "|" + olchovBirligi;
    }

    static Mahsulot fayldanOqy(const string& qator) {
        Mahsulot m;
        stringstream ss(qator);
        string qism;
        getline(ss, qism, '|'); m.id = stoi(qism);
        getline(ss, m.nomi, '|');
        getline(ss, m.kategoriya, '|');
        getline(ss, qism, '|'); m.narxi = stod(qism);
        getline(ss, qism, '|'); m.zaxira = stoi(qism);
        getline(ss, m.olchovBirligi, '|');
        return m;
    }

    void chiqar() const {
        cout << left
             << setw(4)  << id
             << setw(20) << nomi
             << setw(15) << kategoriya
             << setw(12) << fixed << setprecision(0) << narxi
             << setw(8)  << zaxira
             << setw(8)  << olchovBirligi << endl;
    }
};

class Mijoz {
public:
    int id;
    string ismi;
    string telefon;
    string manzil;
    string roʻyxatdanOtganSana;
    double jamiXarid;

    Mijoz() : id(0), jamiXarid(0) {}
    Mijoz(int id, string ism, string tel, string man)
        : id(id), ismi(ism), telefon(tel), manzil(man), jamiXarid(0) {
        roʻyxatdanOtganSana = hozirgiSana();
    }

    string faylgaYoz() const {
        return to_string(id) + "|" + ismi + "|" + telefon + "|" +
               manzil + "|" + roʻyxatdanOtganSana + "|" + to_string(jamiXarid);
    }

    static Mijoz fayldanOqy(const string& qator) {
        Mijoz m;
        stringstream ss(qator);
        string qism;
        if (!getline(ss, qism, '|')) return m; m.id = stoi(qism);
        getline(ss, m.ismi, '|');
        getline(ss, m.telefon, '|');
        getline(ss, m.manzil, '|');
        getline(ss, m.roʻyxatdanOtganSana, '|');
        getline(ss, qism, '|'); m.jamiXarid = stod(qism);
        return m;
    }

    void chiqar() const {
        cout << left
             << setw(4)  << id
             << setw(20) << ismi
             << setw(15) << telefon
             << setw(20) << manzil
             << setw(12) << fixed << setprecision(0) << jamiXarid << " so'm" << endl;
    }
};

struct BuyurtmaElement {
    int mahsulotId;
    string mahsulotNomi;
    int miqdor;
    double narxi;
    double jami;
};

class Buyurtma {
public:
    int id;
    int mijozId;
    string mijozIsmi;
    string sana;
    string holat;
    string tolovHolati;
    vector<BuyurtmaElement> elementlar;
    double jamisumma;
    double tolanganSumma;
    string izoh;

    Buyurtma() : id(0), mijozId(0), jamisumma(0), tolanganSumma(0) {}

    double qoldiqHisoblash() const {
        return jamisumma - tolanganSumma;
    }

    void tolovHolatiniYangilash() {
        if (tolanganSumma <= 0) tolovHolati = "Tolanmagan";
        else if (tolanganSumma >= jamisumma) tolovHolati = "Tolangan";
        else tolovHolati = "Qisman";
    }

    string faylgaYoz() const {
        string res = to_string(id) + "|" + to_string(mijozId) + "|" + mijozIsmi + "|" +
                     sana + "|" + holat + "|" + tolovHolati + "|" +
                     to_string(jamisumma) + "|" + to_string(tolanganSumma) + "|" + izoh + "\n";
        for (const auto& e : elementlar) {
            res += "  ITEM|" + to_string(e.mahsulotId) + "|" + e.mahsulotNomi + "|" +
                   to_string(e.miqdor) + "|" + to_string(e.narxi) + "|" + to_string(e.jami) + "\n";
        }
        return res;
    }

    void chiqar() const {
        string holatRangi = YELLOW;
        if (holat == "Yetkazildi") holatRangi = GREEN;
        else if (holat == "Bekor qilindi") holatRangi = RED;
        else if (holat == "Jarayonda") holatRangi = CYAN;

        string tolovRangi = RED;
        if (tolovHolati == "Tolangan") tolovRangi = GREEN;
        else if (tolovHolati == "Qisman") tolovRangi = YELLOW;

        cout << left
             << setw(5)  << id
             << setw(18) << mijozIsmi
             << setw(12) << sana
             << holatRangi << setw(14) << holat << RESET
             << tolovRangi << setw(12) << tolovHolati << RESET
             << setw(14) << fixed << setprecision(0) << jamisumma << " so'm" << endl;
    }
};

class SavdoTizimi {
private:
    vector<Mahsulot>  mahsulotlar;
    vector<Mijoz>     mijozlar;
    vector<Buyurtma>  buyurtmalar;

    int keyingiMahsulotId = 1;
    int keyingiMijozId    = 1;
    int keyingiBuyurtmaId = 1;

    const string MAHSULOT_FAYL  = "mahsulotlar.dat";
    const string MIJOZ_FAYL     = "mijozlar.dat";
    const string BUYURTMA_FAYL  = "buyurtmalar.dat";

public:
    SavdoTizimi() {
        maʼlumotlarniYukla();
    }

    ~SavdoTizimi() {
        maʼlumotlarniSaqla();
    }

    void maʼlumotlarniYukla() {
        yukla_mahsulotlar();
        yukla_mijozlar();
        yukla_buyurtmalar();
    }

    void maʼlumotlarniSaqla() {
        saqla_mahsulotlar();
        saqla_mijozlar();
        saqla_buyurtmalar();
    }

    void yukla_mahsulotlar() {
        ifstream f(MAHSULOT_FAYL);
        if (!f) return;
        string qator;
        while (getline(f, qator)) {
            if (qator.empty()) continue;
            try {
                Mahsulot m = Mahsulot::fayldanOqy(qator);
                mahsulotlar.push_back(m);
                if (m.id >= keyingiMahsulotId) keyingiMahsulotId = m.id + 1;
            } catch (...) {}
        }
    }

    void yukla_mijozlar() {
        ifstream f(MIJOZ_FAYL);
        if (!f) return;
        string qator;
        while (getline(f, qator)) {
            if (qator.empty()) continue;
            try {
                Mijoz m = Mijoz::fayldanOqy(qator);
                mijozlar.push_back(m);
                if (m.id >= keyingiMijozId) keyingiMijozId = m.id + 1;
            } catch (...) {}
        }
    }

    void yukla_buyurtmalar() {
        ifstream f(BUYURTMA_FAYL);
        if (!f) return;
        string qator;
        Buyurtma* joriy = nullptr;
        while (getline(f, qator)) {
            if (qator.empty()) continue;
            if (qator.substr(0, 6) == "  ITEM") {
                if (!joriy) continue;
                stringstream ss(qator.substr(7));
                BuyurtmaElement e;
                string q;
                getline(ss, q, '|'); e.mahsulotId = stoi(q);
                getline(ss, e.mahsulotNomi, '|');
                getline(ss, q, '|'); e.miqdor = stoi(q);
                getline(ss, q, '|'); e.narxi = stod(q);
                getline(ss, q, '|'); e.jami = stod(q);
                joriy->elementlar.push_back(e);
            } else {
                try {
                    buyurtmalar.push_back(Buyurtma());
                    joriy = &buyurtmalar.back();
                    stringstream ss(qator);
                    string q;
                    getline(ss, q, '|'); joriy->id = stoi(q);
                    getline(ss, q, '|'); joriy->mijozId = stoi(q);
                    getline(ss, joriy->mijozIsmi, '|');
                    getline(ss, joriy->sana, '|');
                    getline(ss, joriy->holat, '|');
                    getline(ss, joriy->tolovHolati, '|');
                    getline(ss, q, '|'); joriy->jamisumma = stod(q);
                    getline(ss, q, '|'); joriy->tolanganSumma = stod(q);
                    getline(ss, joriy->izoh, '|');
                    if (joriy->id >= keyingiBuyurtmaId) keyingiBuyurtmaId = joriy->id + 1;
                } catch (...) { buyurtmalar.pop_back(); joriy = nullptr; }
            }
        }
    }

    void saqla_mahsulotlar() {
        ofstream f(MAHSULOT_FAYL);
        for (const auto& m : mahsulotlar) f << m.faylgaYoz() << "\n";
    }

    void saqla_mijozlar() {
        ofstream f(MIJOZ_FAYL);
        for (const auto& m : mijozlar) f << m.faylgaYoz() << "\n";
    }

    void saqla_buyurtmalar() {
        ofstream f(BUYURTMA_FAYL);
        for (const auto& b : buyurtmalar) f << b.faylgaYoz();
    }

    void mahsulotlarMenyusi() {
        while (true) {
            sarlavha("MAHSULOTLAR KATALOGI");
            cout << BOLD;
            cout << "  1. Barcha mahsulotlarni ko'rish\n";
            cout << "  2. Yangi mahsulot qo'shish\n";
            cout << "  3. Mahsulotni tahrirlash\n";
            cout << "  4. Mahsulotni o'chirish\n";
            cout << "  5. Zaxirani yangilash\n";
            cout << "  0. Ortga\n";
            cout << RESET;
            chiziq();
            int tanlov = xavfsizInt("Tanlov: ", 0, 5);
            switch (tanlov) {
                case 1: mahsulotlarRoyxati(); break;
                case 2: mahsulotQosh(); break;
                case 3: mahsulotTahrirlash(); break;
                case 4: mahsulotOchir(); break;
                case 5: zaxiraYangilash(); break;
                case 0: return;
            }
        }
    }

    void mahsulotlarRoyxati() {
        sarlavha("MAHSULOTLAR RO'YXATI");
        if (mahsulotlar.empty()) {
            cout << YELLOW << "  Mahsulotlar mavjud emas.\n" << RESET;
            cout << "\nDavom etish uchun Enter...\n"; cin.get();
            return;
        }
        cout << BOLD;
        cout << left << setw(4) << "ID" << setw(20) << "Nomi"
             << setw(15) << "Kategoriya" << setw(12) << "Narxi (so'm)"
             << setw(8)  << "Zaxira" << setw(8) << "O'lchov" << endl;
        cout << RESET;
        chiziq();
        for (const auto& m : mahsulotlar) m.chiqar();
        chiziq();
        cout << GREEN << "  Jami: " << mahsulotlar.size() << " ta mahsulot\n" << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void mahsulotQosh() {
        sarlavha("YANGI MAHSULOT QO'SHISH");
        Mahsulot m;
        m.id = keyingiMahsulotId++;
        cout << "  Mahsulot nomi    : "; getline(cin, m.nomi);
        cout << "  Kategoriya       : "; getline(cin, m.kategoriya);
        m.narxi   = xavfsizDouble("  Narxi (so'm)     : ");
        m.zaxira  = xavfsizInt("  Zaxira miqdori   : ", 0);
        cout << "  O'lchov birligi  : "; getline(cin, m.olchovBirligi);
        mahsulotlar.push_back(m);
        saqla_mahsulotlar();
        cout << GREEN << "\n  ✓ Mahsulot muvaffaqiyatli qo'shildi! (ID: " << m.id << ")\n" << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void mahsulotTahrirlash() {
        sarlavha("MAHSULOTNI TAHRIRLASH");
        mahsulotlarRoyxatQisqa();
        int id = xavfsizInt("  Tahrirlash uchun ID: ", 1);
        auto it = find_if(mahsulotlar.begin(), mahsulotlar.end(), [id](const Mahsulot& m){ return m.id == id; });
        if (it == mahsulotlar.end()) { cout << RED << "  Mahsulot topilmadi!\n" << RESET; cin.get(); return; }
        cout << "  Yangi nomi (" << it->nomi << "): "; string s; getline(cin, s);
        if (!s.empty()) it->nomi = s;
        cout << "  Yangi narxi (" << it->narxi << "): "; getline(cin, s);
        if (!s.empty()) it->narxi = stod(s);
        saqla_mahsulotlar();
        cout << GREEN << "\n  ✓ Mahsulot yangilandi!\n" << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void mahsulotOchir() {
        sarlavha("MAHSULOTNI O'CHIRISH");
        mahsulotlarRoyxatQisqa();
        int id = xavfsizInt("  O'chirish uchun ID: ", 1);
        auto it = find_if(mahsulotlar.begin(), mahsulotlar.end(), [id](const Mahsulot& m){ return m.id == id; });
        if (it == mahsulotlar.end()) { cout << RED << "  Mahsulot topilmadi!\n" << RESET; cin.get(); return; }
        cout << RED << "  \"" << it->nomi << "\" o'chirilsinmi? (ha/yoq): " << RESET;
        string tasdiqlash; getline(cin, tasdiqlash);
        if (tasdiqlash == "ha") {
            mahsulotlar.erase(it);
            saqla_mahsulotlar();
            cout << GREEN << "  ✓ O'chirildi!\n" << RESET;
        } else cout << YELLOW << "  Bekor qilindi.\n" << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void zaxiraYangilash() {
        sarlavha("ZAXIRANI YANGILASH");
        mahsulotlarRoyxatQisqa();
        int id = xavfsizInt("  Mahsulot ID: ", 1);
        auto it = find_if(mahsulotlar.begin(), mahsulotlar.end(), [id](const Mahsulot& m){ return m.id == id; });
        if (it == mahsulotlar.end()) { cout << RED << "  Topilmadi!\n" << RESET; cin.get(); return; }
        cout << "  Joriy zaxira: " << it->zaxira << "\n";
        int yangi = xavfsizInt("  Yangi zaxira miqdori: ", 0);
        it->zaxira = yangi;
        saqla_mahsulotlar();
        cout << GREEN << "  ✓ Zaxira yangilandi!\n" << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void mahsulotlarRoyxatQisqa() {
        cout << CYAN;
        for (const auto& m : mahsulotlar)
            cout << "  [" << m.id << "] " << m.nomi << " - " << fixed << setprecision(0) << m.narxi << " so'm (zaxira: " << m.zaxira << ")\n";
        cout << RESET;
    }

    void mijozlarMenyusi() {
        while (true) {
            sarlavha("MIJOZLAR BAZASI");
            cout << BOLD;
            cout << "  1. Barcha mijozlarni ko'rish\n";
            cout << "  2. Yangi mijoz qo'shish\n";
            cout << "  3. Mijozni qidirish\n";
            cout << "  4. Mijoz buyurtmalarini ko'rish\n";
            cout << "  0. Ortga\n";
            cout << RESET;
            chiziq();
            int tanlov = xavfsizInt("Tanlov: ", 0, 4);
            switch (tanlov) {
                case 1: mijozlarRoyxati(); break;
                case 2: mijozQosh(); break;
                case 3: mijozQidirish(); break;
                case 4: mijozBuyurtmalari(); break;
                case 0: return;
            }
        }
    }

    void mijozlarRoyxati() {
        sarlavha("MIJOZLAR RO'YXATI");
        if (mijozlar.empty()) { cout << YELLOW << "  Mijozlar mavjud emas.\n" << RESET; cin.get(); return; }
        cout << BOLD << left << setw(4) << "ID" << setw(20) << "Ismi"
             << setw(15) << "Telefon" << setw(20) << "Manzil"
             << setw(18) << "Jami xarid (so'm)" << endl << RESET;
        chiziq();
        for (const auto& m : mijozlar) m.chiqar();
        chiziq();
        cout << GREEN << "  Jami: " << mijozlar.size() << " ta mijoz\n" << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void mijozQosh() {
        sarlavha("YANGI MIJOZ QO'SHISH");
        Mijoz m;
        m.id = keyingiMijozId++;
        cout << "  Ismi familiyasi : "; getline(cin, m.ismi);
        cout << "  Telefon raqami  : "; getline(cin, m.telefon);
        cout << "  Manzili         : "; getline(cin, m.manzil);
        m.roʻyxatdanOtganSana = hozirgiSana();
        m.jamiXarid = 0;
        mijozlar.push_back(m);
        saqla_mijozlar();
        cout << GREEN << "\n  ✓ Mijoz qo'shildi! (ID: " << m.id << ")\n" << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void mijozQidirish() {
        sarlavha("MIJOZNI QIDIRISH");
        cout << "  Ism yoki telefon kiriting: ";
        string kalit; getline(cin, kalit);
        transform(kalit.begin(), kalit.end(), kalit.begin(), [](unsigned char c){ return std::tolower(c); });
        bool topildi = false;
        for (const auto& m : mijozlar) {
            string ism = m.ismi;
            transform(ism.begin(), ism.end(), ism.begin(), [](unsigned char c){ return std::tolower(c); });
            if (ism.find(kalit) != string::npos || m.telefon.find(kalit) != string::npos) {
                m.chiqar();
                topildi = true;
            }
        }
        if (!topildi) cout << RED << "  Topilmadi!\n" << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void mijozBuyurtmalari() {
        sarlavha("MIJOZ BUYURTMALARI");
        cout << "  Mijoz ID: ";
        int id; cin >> id; inputTozala();
        auto mit = find_if(mijozlar.begin(), mijozlar.end(), [id](const Mijoz& m){ return m.id == id; });
        if (mit == mijozlar.end()) { cout << RED << "  Mijoz topilmadi!\n" << RESET; cin.get(); return; }
        cout << BOLD << "\n  Mijoz: " << mit->ismi << " | Tel: " << mit->telefon << "\n" << RESET;
        chiziq();
        bool bor = false;
        for (const auto& b : buyurtmalar) {
            if (b.mijozId == id) { b.chiqar(); bor = true; }
        }
        if (!bor) cout << YELLOW << "  Bu mijozning buyurtmalari yo'q.\n" << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void buyurtmalarMenyusi() {
        while (true) {
            sarlavha("BUYURTMALAR BOSHQARUVI");
            cout << BOLD;
            cout << "  1. Barcha buyurtmalarni ko'rish\n";
            cout << "  2. Yangi buyurtma qabul qilish\n";
            cout << "  3. Buyurtma tafsilotlari\n";
            cout << "  4. Buyurtma holatini o'zgartirish\n";
            cout << "  5. To'lov qabul qilish\n";
            cout << "  6. Buyurtmani bekor qilish\n";
            cout << "  0. Ortga\n";
            cout << RESET;
            chiziq();
            int tanlov = xavfsizInt("Tanlov: ", 0, 6);
            switch (tanlov) {
                case 1: buyurtmalarRoyxati(); break;
                case 2: yangi_buyurtma(); break;
                case 3: buyurtmaTafsiloti(); break;
                case 4: buyurtmaHolatOzgartir(); break;
                case 5: tolovQabul(); break;
                case 6: buyurtmaBekorQilish(); break;
                case 0: return;
            }
        }
    }

    void buyurtmalarRoyxati(bool barcha = true) {
        sarlavha("BUYURTMALAR RO'YXATI");
        if (buyurtmalar.empty()) { cout << YELLOW << "  Buyurtmalar mavjud emas.\n" << RESET; cin.get(); return; }
        cout << BOLD << left << setw(5) << "ID" << setw(18) << "Mijoz"
             << setw(12) << "Sana" << setw(14) << "Holat"
             << setw(12) << "To'lov" << setw(14) << "Summa" << endl << RESET;
        chiziq();
        double jami = 0;
        int hisoblanganlar = 0;
        for (const auto& b : buyurtmalar) {
            b.chiqar();
            if (b.holat != "Bekor qilindi") {
                jami += b.jamisumma;
                hisoblanganlar++;
            }
        }
        chiziq();
        cout << GREEN << "  Jami: " << buyurtmalar.size() << " ta buyurtma ("
             << hisoblanganlar << " tasi faol) | Umumiy summa: "
             << fixed << setprecision(0) << jami << " so'm\n" << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void yangi_buyurtma() {
        sarlavha("YANGI BUYURTMA QABUL QILISH");
        if (mijozlar.empty()) { cout << RED << "  Avval mijoz qo'shing!\n" << RESET; cin.get(); return; }
        if (mahsulotlar.empty()) { cout << RED << "  Avval mahsulot qo'shing!\n" << RESET; cin.get(); return; }

        Buyurtma b;
        b.id   = keyingiBuyurtmaId++;
        b.sana = hozirgiVaqt();
        b.holat = "Yangi";
        b.tolovHolati = "Tolanmagan";
        b.jamisumma = 0;
        b.tolanganSumma = 0;

        cout << CYAN << "\n  --- Mijozlar ---\n" << RESET;
        for (const auto& m : mijozlar)
            cout << "  [" << m.id << "] " << m.ismi << " (" << m.telefon << ")\n";
        b.mijozId = xavfsizInt("\n  Mijoz ID: ", 1);
        auto mit = find_if(mijozlar.begin(), mijozlar.end(), [&b](const Mijoz& m){ return m.id == b.mijozId; });
        if (mit == mijozlar.end()) { cout << RED << "  Mijoz topilmadi!\n" << RESET; keyingiBuyurtmaId--; cin.get(); return; }
        b.mijozIsmi = mit->ismi;

        while (true) {
            cout << CYAN << "\n  --- Mahsulotlar ---\n" << RESET;
            mahsulotlarRoyxatQisqa();
            cout << "  (0 - buyurtmani yakunlash)\n";
            int mid = xavfsizInt("  Mahsulot ID: ", 0);
            if (mid == 0) break;
            auto pit = find_if(mahsulotlar.begin(), mahsulotlar.end(), [mid](const Mahsulot& m){ return m.id == mid; });
            if (pit == mahsulotlar.end()) { cout << RED << "  Mahsulot topilmadi!\n" << RESET; continue; }
            if (pit->zaxira == 0) { cout << RED << "  Zaxirada yo'q!\n" << RESET; continue; }
            int miqdor = xavfsizInt("  Miqdor (max: " + to_string(pit->zaxira) + "): ", 1, pit->zaxira);
            BuyurtmaElement e;
            e.mahsulotId   = pit->id;
            e.mahsulotNomi = pit->nomi;
            e.miqdor       = miqdor;
            e.narxi        = pit->narxi;
            e.jami         = pit->narxi * miqdor;
            b.elementlar.push_back(e);
            b.jamisumma += e.jami;
            pit->zaxira -= miqdor;
            cout << GREEN << "  ✓ Qo'shildi: " << pit->nomi << " x" << miqdor
                 << " = " << fixed << setprecision(0) << e.jami << " so'm\n" << RESET;
        }

        if (b.elementlar.empty()) {
            cout << YELLOW << "  Buyurtmada mahsulot yo'q. Bekor qilindi.\n" << RESET;
            keyingiBuyurtmaId--;
            cin.get(); return;
        }

        cout << "  Izoh (ixtiyoriy): "; getline(cin, b.izoh);

        buyurtmalar.push_back(b);
        mit->jamiXarid += b.jamisumma;
        saqla_buyurtmalar();
        saqla_mahsulotlar();
        saqla_mijozlar();

        cout << GREEN << BOLD;
        chiziq('*');
        cout << "  ✓ Buyurtma #" << b.id << " qabul qilindi!\n";
        cout << "  Mijoz    : " << b.mijozIsmi << "\n";
        cout << "  Jami summa: " << fixed << setprecision(0) << b.jamisumma << " so'm\n";
        chiziq('*');
        cout << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void buyurtmaTafsiloti() {
        sarlavha("BUYURTMA TAFSILOTLARI");
        int id = xavfsizInt("  Buyurtma ID: ", 1);
        auto it = find_if(buyurtmalar.begin(), buyurtmalar.end(), [id](const Buyurtma& b){ return b.id == id; });
        if (it == buyurtmalar.end()) { cout << RED << "  Topilmadi!\n" << RESET; cin.get(); return; }
        const Buyurtma& b = *it;
        chiziq('=');
        cout << BOLD << "  Buyurtma #" << b.id << "\n" << RESET;
        cout << "  Mijoz    : " << b.mijozIsmi << "\n";
        cout << "  Sana     : " << b.sana << "\n";
        cout << "  Holat    : " << b.holat << "\n";
        cout << "  To'lov   : " << b.tolovHolati << "\n";
        if (!b.izoh.empty()) cout << "  Izoh     : " << b.izoh << "\n";
        chiziq();
        cout << BOLD << left << setw(5) << "ID" << setw(22) << "Mahsulot"
             << setw(8) << "Miqdor" << setw(14) << "Narxi" << "Jami\n" << RESET;
        chiziq();
        for (const auto& e : b.elementlar) {
            cout << left << setw(5) << e.mahsulotId << setw(22) << e.mahsulotNomi
                 << setw(8) << e.miqdor
                 << setw(14) << fixed << setprecision(0) << e.narxi
                 << fixed << setprecision(0) << e.jami << " so'm\n";
        }
        chiziq();
        cout << BOLD << "  Jami summa   : " << fixed << setprecision(0) << b.jamisumma << " so'm\n";
        cout << GREEN << "  To'langan    : " << b.tolanganSumma << " so'm\n";
        cout << RED   << "  Qoldiq       : " << b.qoldiqHisoblash() << " so'm\n" << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void buyurtmaHolatOzgartir() {
        sarlavha("BUYURTMA HOLATI");
        int id = xavfsizInt("  Buyurtma ID: ", 1);
        auto it = find_if(buyurtmalar.begin(), buyurtmalar.end(), [id](const Buyurtma& b){ return b.id == id; });
        if (it == buyurtmalar.end()) { cout << RED << "  Topilmadi!\n" << RESET; cin.get(); return; }
        
        if (it->holat == "Bekor qilindi") {
            cout << RED << "  Bekor qilingan buyurtma holatini o'zgartirib bo'lmaydi!\n" << RESET;
            cin.get(); return;
        }

        cout << "  Joriy holat: " << it->holat << "\n\n";
        cout << "  1. Yangi\n  2. Jarayonda\n  3. Yetkazildi\n";
        cout << "  (Bekor qilish uchun Asosiy menyudagi 6-bo'limdan foydalaning)\n";
        int t = xavfsizInt("  Yangi holat: ", 1, 3);
        string holatlar[] = {"Yangi", "Jarayonda", "Yetkazildi"};
        it->holat = holatlar[t-1];
        saqla_buyurtmalar();
        cout << GREEN << "  ✓ Holat yangilandi: " << it->holat << "\n" << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void tolovQabul() {
        sarlavha("TO'LOV QABUL QILISH");
        int id = xavfsizInt("  Buyurtma ID: ", 1);
        auto it = find_if(buyurtmalar.begin(), buyurtmalar.end(), [id](const Buyurtma& b){ return b.id == id; });
        if (it == buyurtmalar.end()) { cout << RED << "  Topilmadi!\n" << RESET; cin.get(); return; }
        
        if (it->holat == "Bekor qilindi") {
            cout << RED << "  Bekor qilingan buyurtma uchun to'lov qabul qilinmaydi!\n" << RESET;
            cin.get(); return;
        }

        double qoldiq = it->qoldiqHisoblash();
        cout << "  Jami summa   : " << fixed << setprecision(0) << it->jamisumma << " so'm\n";
        cout << "  To'langan    : " << it->tolanganSumma << " so'm\n";
        cout << RED << "  Qoldiq       : " << qoldiq << " so'm\n" << RESET;
        if (qoldiq <= 0) { cout << GREEN << "  Bu buyurtma to'liq to'langan!\n" << RESET; cin.get(); return; }
        double summa = xavfsizDouble("  Qabul qilinadigan summa: ", 0.01);
        if (summa > qoldiq) summa = qoldiq;
        it->tolanganSumma += summa;
        it->tolovHolatiniYangilash();
        saqla_buyurtmalar();
        cout << GREEN << "  ✓ " << fixed << setprecision(0) << summa << " so'm qabul qilindi!\n";
        cout << "  To'lov holati: " << it->tolovHolati << "\n" << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void buyurtmaBekorQilish() {
        sarlavha("BUYURTMANI BEKOR QILISH");
        int id = xavfsizInt("  Buyurtma ID: ", 1);
        auto it = find_if(buyurtmalar.begin(), buyurtmalar.end(), [id](const Buyurtma& b){ return b.id == id; });
        if (it == buyurtmalar.end()) { cout << RED << "  Topilmadi!\n" << RESET; cin.get(); return; }
        if (it->holat == "Bekor qilindi") { cout << YELLOW << "  Allaqachon bekor qilingan.\n" << RESET; cin.get(); return; }
        
        cout << RED << "  Buyurtma #" << it->id << " bekor qilinsinmi? (ha/yoq): " << RESET;
        string t; getline(cin, t);
        if (t == "ha") {
            for (const auto& e : it->elementlar) {
                auto pit = find_if(mahsulotlar.begin(), mahsulotlar.end(), [&e](const Mahsulot& m){ return m.id == e.mahsulotId; });
                if (pit != mahsulotlar.end()) pit->zaxira += e.miqdor;
            }
            
            auto mit = find_if(mijozlar.begin(), mijozlar.end(), [&](const Mijoz& m){ return m.id == it->mijozId; });
            if (mit != mijozlar.end()) {
                mit->jamiXarid -= it->jamisumma;
                if (mit->jamiXarid < 0) mit->jamiXarid = 0;
            }

            it->holat = "Bekor qilindi";
            saqla_buyurtmalar(); saqla_mahsulotlar(); saqla_mijozlar();
            cout << GREEN << "  ✓ Bekor qilindi va zaxira qaytarildi.\n" << RESET;
        } else cout << YELLOW << "  Amal bekor qilindi.\n" << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void hisobotlarMenyusi() {
        while (true) {
            sarlavha("HISOBOTLAR VA STATISTIKA");
            cout << BOLD;
            cout << "  1. Umumiy statistika\n";
            cout << "  2. Kunlik savdo hisoboti\n";
            cout << "  3. To'lanmagan buyurtmalar\n";
            cout << "  4. Eng ko'p sotilgan mahsulotlar\n";
            cout << "  5. Eng faol mijozlar\n";
            cout << "  0. Ortga\n";
            cout << RESET;
            chiziq();
            int t = xavfsizInt("Tanlov: ", 0, 5);
            switch (t) {
                case 1: umumiyStatistika(); break;
                case 2: kunlikHisobot(); break;
                case 3: tolanmaganBuyurtmalar(); break;
                case 4: engKopSotilgan(); break;
                case 5: engFaolMijozlar(); break;
                case 0: return;
            }
        }
    }

    void umumiyStatistika() {
        sarlavha("UMUMIY STATISTIKA");
        int yangi=0, jarayonda=0, yetkazildi=0, bekor=0;
        double jami_daromad=0, tolangan=0, qoldiq=0;
        for (const auto& b : buyurtmalar) {
            if      (b.holat == "Yangi")          yangi++;
            else if (b.holat == "Jarayonda")       jarayonda++;
            else if (b.holat == "Yetkazildi")      yetkazildi++;
            else if (b.holat == "Bekor qilindi")   bekor++;
            
            if (b.holat != "Bekor qilindi") {
                jami_daromad += b.jamisumma;
                tolangan     += b.tolanganSumma;
                qoldiq       += b.qoldiqHisoblash();
            }
        }
        int kam_zaxira = 0;
        for (const auto& m : mahsulotlar) if (m.zaxira < 5) kam_zaxira++;

        chiziq();
        cout << BOLD << "\n  BUYURTMALAR:\n" << RESET;
        cout << "  " << YELLOW  << "Yangi      : " << yangi      << "\n" << RESET;
        cout << "  " << CYAN    << "Jarayonda  : " << jarayonda  << "\n" << RESET;
        cout << "  " << GREEN   << "Yetkazildi : " << yetkazildi << "\n" << RESET;
        cout << "  " << RED     << "Bekor      : " << bekor      << "\n" << RESET;
        cout << "  " << "Jami   : " << buyurtmalar.size()        << "\n";

        cout << BOLD << "\n  MOLIYAVIY (Bekor qilinganlarsiz):\n" << RESET;
        cout << "  Jami savdo   : " << GREEN << fixed << setprecision(0) << jami_daromad << " so'm\n" << RESET;
        cout << "  To'langan    : " << GREEN << tolangan << " so'm\n" << RESET;
        cout << "  Qoldiq qarzdorlik: " << RED << qoldiq << " so'm\n" << RESET;

        cout << BOLD << "\n  OMBOR:\n" << RESET;
        cout << "  Jami mahsulot turlari : " << mahsulotlar.size() << "\n";
        if (kam_zaxira > 0)
            cout << "  " << RED << "Kam zaxira (< 5): " << kam_zaxira << " ta mahsulot\n" << RESET;

        cout << BOLD << "\n  MIJOZLAR:\n" << RESET;
        cout << "  Jami mijozlar : " << mijozlar.size() << "\n";
        chiziq();
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void kunlikHisobot() {
        sarlavha("KUNLIK SAVDO HISOBOTI");
        string bugun = hozirgiSana();
        cout << "  Sana (" << bugun << "): ";
        string sana; getline(cin, sana);
        if (sana.empty()) sana = bugun;
        int son = 0; double jami = 0;
        for (const auto& b : buyurtmalar) {
            if (b.sana.substr(0,10) == sana && b.holat != "Bekor qilindi") {
                b.chiqar(); son++; jami += b.jamisumma;
            }
        }
        chiziq();
        cout << GREEN << "  " << sana << " - " << son << " ta faol buyurtma | "
             << fixed << setprecision(0) << jami << " so'm\n" << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void tolanmaganBuyurtmalar() {
        sarlavha("TO'LANMAGAN BUYURTMALAR");
        double jami = 0; bool bor = false;
        cout << BOLD << left << setw(5) << "ID" << setw(18) << "Mijoz"
             << setw(12) << "Sana" << setw(14) << "Holat"
             << setw(12) << "To'lov" << "Qoldiq\n" << RESET;
        chiziq();
        for (const auto& b : buyurtmalar) {
            if (b.tolovHolati != "Tolangan" && b.holat != "Bekor qilindi") {
                b.chiqar();
                jami += b.qoldiqHisoblash();
                bor = true;
            }
        }
        if (!bor) cout << GREEN << "  Barcha faol buyurtmalar to'langan!\n" << RESET;
        chiziq();
        cout << RED << "  Jami qarzdorlik: " << fixed << setprecision(0) << jami << " so'm\n" << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void engKopSotilgan() {
        sarlavha("ENG KO'P SOTILGAN MAHSULOTLAR");
        map<string, pair<int,double>> stat;
        for (const auto& b : buyurtmalar) {
            if (b.holat == "Bekor qilindi") continue;
            for (const auto& e : b.elementlar) {
                stat[e.mahsulotNomi].first  += e.miqdor;
                stat[e.mahsulotNomi].second += e.jami;
            }
        }
        vector<pair<string,pair<int,double>>> vec(stat.begin(), stat.end());
        sort(vec.begin(), vec.end(), [](const pair<string,pair<int,double>>& a, const pair<string,pair<int,double>>& b){ return a.second.first > b.second.first; });
        cout << BOLD << left << setw(5) << "#" << setw(25) << "Mahsulot"
             << setw(12) << "Miqdor" << "Summa\n" << RESET;
        chiziq();
        int n = 1;
        for (const auto& v : vec) {
            cout << left << setw(5) << n++ << setw(25) << v.first
                 << setw(12) << v.second.first
                 << fixed << setprecision(0) << v.second.second << " so'm\n";
        }
        if (vec.empty()) cout << YELLOW << "  Ma'lumot yo'q.\n" << RESET;
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void engFaolMijozlar() {
        sarlavha("ENG FAOL MIJOZLAR");
        vector<Mijoz> nusxa = mijozlar;
        sort(nusxa.begin(), nusxa.end(), [](const Mijoz& a, const Mijoz& b){ return a.jamiXarid > b.jamiXarid; });
        cout << BOLD << left << setw(5) << "#" << setw(20) << "Mijoz"
             << setw(15) << "Telefon" << "Jami xarid\n" << RESET;
        chiziq();
        int n = 1;
        for (const auto& m : nusxa) {
            cout << left << setw(5) << n++ << setw(20) << m.ismi
                 << setw(15) << m.telefon
                 << fixed << setprecision(0) << m.jamiXarid << " so'm\n";
        }
        cout << "\nDavom etish uchun Enter..."; cin.get();
    }

    void ishga_tushir() {
        if (mahsulotlar.empty()) demoMaʼlumotlar();

        while (true) {
            ekranniTozala();
            sarlavha("CHAKANA SAVDO TIZIMI");
            cout << "  " << CYAN << hozirgiVaqt() << RESET << "\n\n";
            cout << BOLD;
            cout << "  " << GREEN   << "1." << RESET << "  Mahsulotlar katalogi\n";
            cout << "  " << GREEN   << "2." << RESET << "  Mijozlar bazasi\n";
            cout << "  " << GREEN   << "3." << RESET << "  Buyurtmalar boshqaruvi\n";
            cout << "  " << GREEN   << "4." << RESET << "  Hisobotlar va statistika\n";
            cout << "  " << RED     << "0." << RESET << "  Chiqish\n\n";
            chiziq();
            int tanlov = xavfsizInt("Tanlov: ", 0, 4);
            if (tanlov == 0) {
                maʼlumotlarniSaqla();
                cout << GREEN << "\n  Ma'lumotlar saqlandi. Xayr!\n\n" << RESET;
                break;
            }
            ekranniTozala();
            switch (tanlov) {
                case 1: mahsulotlarMenyusi(); break;
                case 2: mijozlarMenyusi();    break;
                case 3: buyurtmalarMenyusi(); break;
                case 4: hisobotlarMenyusi();  break;
            }
        }
    }

    void demoMaʼlumotlar() {
        mahsulotlar = {
            {1, "Olma",         "Meva-sabzavot", 8000,  120, "kg"},
            {2, "Non",          "Oziq-ovqat",    3500,  80,  "dona"},
            {3, "Sut (1L)",     "Sut mahsuloti", 12000, 50,  "dona"},
            {4, "Shampun",      "Gigiyena",      25000, 30,  "dona"},
            {5, "Makaron (1kg)","Oziq-ovqat",    9000,  60,  "kg"},
            {6, "Tuxum (10ta)", "Oziq-ovqat",    20000, 40,  "quti"},
        };
        keyingiMahsulotId = 7;
        mijozlar = {
            {1, "Karimov Bobur",    "+998901234567", "Toshkent, Yunusobod"},
            {2, "Rahimova Dilnoza", "+998931234567", "Toshkent, Chilonzor"},
            {3, "Yusupov Sanjar",   "+998911234567", "Samarqand"},
        };
        for(auto& m : mijozlar) m.jamiXarid = 0;
        keyingiMijozId = 4;
        saqla_mahsulotlar();
        saqla_mijozlar();
    }
};

int main() {
    cout << BOLD << GREEN;
    cout << "\n  ╔══════════════════════════════════════════╗\n";
    cout << "  ║    CHAKANA SAVDO KORXONASI TIZIMI       ║\n";
    cout << "  ║         Yuklanmoqda...                  ║\n";
    cout << "  ╚══════════════════════════════════════════╝\n\n" << RESET;

    SavdoTizimi tizim;
    tizim.ishga_tushir();
    return 0;
}
