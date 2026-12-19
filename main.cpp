#include <chrono>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

vector<string> sadalit(const string& teksts, char atdalitajs);
bool nolasitRindu(istream& plusma, string& rinda);
string ielasitTekstu();
int ielasitVeselu(int mazakais, int lielakais);
double ielasitSkaitli();

class Speletajs
{
private:
    string vards;
    bool meistarsPavars;

public:
    Speletajs();

    string iegutVardu() const;
    bool irmeistarsPavars() const;

    void iestatitVardu(const string& jaunsVards);
    void iestatitMeistaraStatusu(bool statuss);
};

class Recepte
{
private:
    int id;
    string nosaukums;
    string grutiba;
    bool atbloketa;
    int labakaisRezultats;
    int meginajumi;
    vector<string> soli;

public:
    Recepte(int jaunsId, const string& jaunsNosaukums, const string& jaunaGrutiba);

    int iegutId() const;
    const string& iegutNosaukumu() const;
    const string& iegutGrutibu() const;
    bool irAtbloketa() const;
    int iegutLabakoRezultatu() const;
    int iegutMeginajumus() const;
    const vector<string>& iegutSoli() const;

    void pievienotSoli(const string& solis);
    void atjauninatStatistiku(int rezultats);
    void atbloket();
    void iestatitProgresu(bool jaunaAtbloketa, int jaunsRezultats, int jaunieMeginajumi);
};

class Minispeles
{
public:
    bool speletAtbilzuIzveli(const string& jautajums, const vector<string>& varianti, int pareizaisNumurs);
    bool speletLaikaIzaicinajumu(const string& teksts, const string& vards, double sekundes, double tolerance);
    bool speletSastavdaluDaudzumu(const string& jautajums, const vector<string>& varianti, double pareizaisDaudzums);
};

class FailuParvaldnieks
{
private:
    string mape;
    string speletajaFails;
    string progresaFails;
    string recepsuFails;

    bool soliIrDerigs(const vector<string>& dalas) const;
    void ieladetProgresuNoFaila(vector<Recepte>& receptes) const;

public:
    FailuParvaldnieks();

    bool ieladetSpeletaju(Speletajs& speletajs);
    void saglabatSpeletaju(const Speletajs& speletajs);
    bool ieladetReceptes(vector<Recepte>& receptes);
    void saglabatProgresu(const vector<Recepte>& receptes);
};

class Spele
{
private:
    Speletajs speletajs;
    vector<Recepte> receptes;
    FailuParvaldnieks failuParvaldnieks;
    Minispeles minispeles;

    void izveidotProfilu();
    void receptuIzvelne();
    string uzruna() const;

public:
    void saktSpeli();
    void raditIzvelni();
    void speletRecepti(int indekss);
    void parbauditProgresu();
    void izietNoSpeles();
};

vector<string> sadalit(const string& teksts, char atdalitajs)
{
    vector<string> dalas;
    string dala;
    stringstream plusma(teksts);
    while (getline(plusma, dala, atdalitajs)) dalas.push_back(dala);
    return dalas;
}

bool nolasitRindu(istream& plusma, string& rinda)
{
    if (!getline(plusma, rinda)) return false;
    if (!rinda.empty() && rinda.back() == '\r') rinda.pop_back();
    return true;
}

string ielasitTekstu()
{
    string rinda;
    if (!nolasitRindu(cin, rinda)) {
        cout << "\nIevade beigusies. Spēle tiek aizvērta.\n";
        exit(0);
    }
    return rinda;
}

int ielasitVeselu(int min, int max)
{
    string rinda;
    while (true)
    {
        rinda = ielasitTekstu();
        try
        {
            size_t p;
            int n = stoi(rinda, &p);
            if (p == rinda.size() && n >= min && n <= max) return n;
        }
        catch (...) {}
        cout << "Nederīga ievade. Ievadi skaitli no " << min << " līdz " << max << ": ";
    }
}

double ielasitSkaitli()
{
    while (true)
    {
        string rinda = ielasitTekstu();
        for (char& c : rinda) if (c == ',') c = '.';
        try
        {
            size_t pozicija = 0;
            double skaitlis = stod(rinda, &pozicija);
            if (pozicija == rinda.size()) return skaitlis;
        }
        catch (...) {}
        cout << "Nederīga ievade. Ievadi skaitli: ";
    }
}

Speletajs::Speletajs() : vards("Šefpavārs"), meistarsPavars(false) {}

string Speletajs::iegutVardu() const { return vards; }
bool Speletajs::irmeistarsPavars() const { return meistarsPavars; }
void Speletajs::iestatitVardu(const string& jaunsVards) { vards = jaunsVards; }
void Speletajs::iestatitMeistaraStatusu(bool statuss) { meistarsPavars = statuss; }

Recepte::Recepte(int id, const string& nosaukums, const string& grutiba)
    : id(id), nosaukums(nosaukums), grutiba(grutiba), atbloketa(false), labakaisRezultats(0), meginajumi(0) {}
int Recepte::iegutId() const { return id; }
const string& Recepte::iegutNosaukumu() const { return nosaukums; }
const string& Recepte::iegutGrutibu() const { return grutiba; }
bool Recepte::irAtbloketa() const { return atbloketa; }
int Recepte::iegutLabakoRezultatu() const { return labakaisRezultats; }
int Recepte::iegutMeginajumus() const { return meginajumi; }
const vector<string>& Recepte::iegutSoli() const { return soli; }
void Recepte::pievienotSoli(const string& solis) { soli.push_back(solis); }
void Recepte::atjauninatStatistiku(int rezultats) {
    ++meginajumi;
    if (rezultats > labakaisRezultats) labakaisRezultats = rezultats;
}
void Recepte::atbloket() { atbloketa = true; }
void Recepte::iestatitProgresu(bool jaunaAtbloketa, int jaunsRezultats, int jaunieMeginajumi) {
    atbloketa = jaunaAtbloketa;
    labakaisRezultats = jaunsRezultats;
    meginajumi = jaunieMeginajumi;
}

bool Minispeles::speletAtbilzuIzveli(const string& jautajums, const vector<string>& varianti, int pareizaisNumurs)
{
    cout << jautajums << "\n";
    for (size_t i = 0; i < varianti.size(); i++) cout << i + 1 << ". " << varianti[i] << "\n";
    cout << "Tava izvēle: ";
    int izvele = ielasitVeselu(1, static_cast<int>(varianti.size()));

    if (izvele == pareizaisNumurs) {
        cout << "Pareizi!\n";
        return true;
    }
    cout << "Nepareizi. Pareizā atbilde: " << varianti[pareizaisNumurs - 1] << "\n";
    return false;
}

bool Minispeles::speletLaikaIzaicinajumu(const string& teksts, const string& vards, double sekundes, double tolerance)
{
    cout << teksts << "\n";
    cout << "Taimeris: " << sekundes << " sekundes.\n";
    cout << "Kad taimeris sāksies, ieraksti vārdu \"" << vards << "\" un nospied Enter tieši tad, kad taimeris sasniegs nulli.\n";
    cout << "Nospied Enter, lai sāktu taimeri...";
    ielasitTekstu();

    cout << "Taimeris sākts! Atskaite no " << sekundes << " sekundēm. Raksti: " << vards << "\n";
    auto sakums = chrono::steady_clock::now();
    string ievade = ielasitTekstu();
    auto beigas = chrono::steady_clock::now();
    double pagajis = chrono::duration<double>(beigas - sakums).count();

    cout << fixed << setprecision(2);
    cout << "Tavs laiks: " << pagajis << " sekundes.\n";
    cout << defaultfloat << setprecision(6);

    if (ievade != vards) { cout << "Nepareizs vārds.\n"; return false; }
    if (pagajis < sekundes - tolerance) { cout << "Pārāk agri!\n"; return false; }
    if (pagajis > sekundes + tolerance) { cout << "Pārāk vēlu!\n"; return false; }
    cout << "Lieliski noķerts!\n";
    return true;
}

bool Minispeles::speletSastavdaluDaudzumu(const string& jautajums, const vector<string>& varianti, double pareizaisDaudzums)
{
    cout << jautajums << "\n";
    cout << "Varianti: ";
    for (size_t i = 0; i < varianti.size(); i++)
        cout << varianti[i] << (i + 1 < varianti.size() ? ", " : "");

    cout << "\nIevadi daudzumu: ";
    double atbilde = ielasitSkaitli();

    if (fabs(atbilde - pareizaisDaudzums) < 0.0001) {
        cout << "Pareizs daudzums!\n";
        return true;
    }
    cout << "Nepareizs daudzums. Pareizais daudzums: " << pareizaisDaudzums << "\n";
    return false;
}

FailuParvaldnieks::FailuParvaldnieks()
{
    mape = "dati";
    speletajaFails = mape + "/speletajs.txt";
    progresaFails = mape + "/progress.txt";
    recepsuFails = mape + "/recepsu_dati.txt";
    error_code kluda;
    filesystem::create_directories(mape, kluda);
}

bool FailuParvaldnieks::ieladetSpeletaju(Speletajs& speletajs)
{
    ifstream fails(speletajaFails);
    if (!fails.is_open()) return false;

    string rinda;
    if (!nolasitRindu(fails, rinda)) return false;

    vector<string> dalas = sadalit(rinda, ';');
    if (dalas.size() < 2 || dalas[0].empty()) return false;

    try
    {
        int meistars;
        if (dalas.size() >= 3)
        {
            int dzimums = stoi(dalas[1]);
            if (dzimums < 1 || dzimums > 3) return false;
            meistars = stoi(dalas[2]);
        }
        else
        {
            meistars = stoi(dalas[1]);
        }
        if (meistars != 0 && meistars != 1) return false;
        speletajs.iestatitVardu(dalas[0]);
        speletajs.iestatitMeistaraStatusu(meistars == 1);
    }
    catch (...) { return false; }
    return true;
}

void FailuParvaldnieks::saglabatSpeletaju(const Speletajs& speletajs)
{
    ofstream fails(speletajaFails);
    if (!fails.is_open()) { cout << "Brīdinājums: neizdevās saglabāt spēlētāja datus.\n"; return; }
    fails << speletajs.iegutVardu() << ";"
          << (speletajs.irmeistarsPavars() ? 1 : 0) << "\n";
}

bool FailuParvaldnieks::soliIrDerigs(const vector<string>& dalas) const
{
    if (dalas.empty()) return false;

    try
    {
        if (dalas[0] == "A")
        {
            if (dalas.size() < 4 || dalas[1].empty()) return false;
            vector<string> varianti = sadalit(dalas[2], '|');
            int pareizais = stoi(dalas[3]);
            return varianti.size() >= 3 && varianti.size() <= 4 &&
                   pareizais >= 1 && pareizais <= static_cast<int>(varianti.size());
        }
        if (dalas[0] == "B")
        {
            if (dalas.size() < 5 || dalas[1].empty() || dalas[2].empty()) return false;
            double sekundes = stod(dalas[3]);
            double tolerance = stod(dalas[4]);
            return sekundes > 0 && tolerance >= 0;
        }
        if (dalas[0] == "C")
        {
            if (dalas.size() < 4 || dalas[1].empty()) return false;
            vector<string> varianti = sadalit(dalas[2], '|');
            stod(dalas[3]);
            return varianti.size() >= 2;
        }
    }
    catch (...) { return false; }
    return false;
}

void FailuParvaldnieks::ieladetProgresuNoFaila(vector<Recepte>& receptes) const
{
    ifstream fails(progresaFails);
    if (!fails.is_open()) return;

    string rinda;
    while (nolasitRindu(fails, rinda))
    {
        vector<string> dalas = sadalit(rinda, ';');
        if (dalas.size() < 4) continue;
        try
        {
            int id = stoi(dalas[0]);
            int atbloketa = stoi(dalas[1]);
            int rezultats = stoi(dalas[2]);
            int meginajumi = stoi(dalas[3]);
            if ((atbloketa != 0 && atbloketa != 1) || rezultats < 0 || rezultats > 100 || meginajumi < 0) continue;
            for (Recepte& recepte : receptes)
                if (recepte.iegutId() == id) recepte.iestatitProgresu(atbloketa == 1, rezultats, meginajumi);
        }
        catch (...) {}
    }
}

bool FailuParvaldnieks::ieladetReceptes(vector<Recepte>& receptes)
{
    receptes.clear();
    ifstream fails(recepsuFails);
    if (!fails.is_open()) { cout << "Kluda: recepsu_dati.txt nav atrasts!\n"; return false; }

    string rinda;
    bool deriga = false;

    while (nolasitRindu(fails, rinda))
    {
        vector<string> d = sadalit(rinda, ';');
        if (d.empty()) continue;

        if (d[0] == "R")
        {
            deriga = false;
            if (d.size() < 4 || d[2].empty() || d[3].empty()) continue;

            try
            {
                size_t poz = 0;
                int id = stoi(d[1], &poz);
                if (poz != d[1].size() || id <= 0) continue;
                bool idEksiste = false;
                for (const Recepte& recepte : receptes)
                    if (recepte.iegutId() == id) { idEksiste = true; break; }
                if (idEksiste) continue;
                receptes.emplace_back(id, d[2], d[3]);
                deriga = true;
            }
            catch (...) { continue; }
        }
        else if (deriga && soliIrDerigs(d))
        {
            receptes.back().pievienotSoli(rinda);
        }
    }

    if (receptes.empty()) { cout << "Kluda: nav atrasta neviena deriga recepte!\n"; return false; }

    ieladetProgresuNoFaila(receptes);

    receptes[0].atbloket();
    saglabatProgresu(receptes);

    return true;
}


void FailuParvaldnieks::saglabatProgresu(const vector<Recepte>& receptes)
{
    ofstream fails(progresaFails);
    if (!fails.is_open()) { cout << "Brīdinājums: neizdevās saglabāt progresu.\n"; return; }
    for (const Recepte& recepte : receptes)
        fails << recepte.iegutId() << ";" << (recepte.irAtbloketa() ? 1 : 0) << ";"
              << recepte.iegutLabakoRezultatu() << ";" << recepte.iegutMeginajumus() << "\n";
}


string Spele::uzruna() const
{
    return speletajs.irmeistarsPavars() ? "Chef " + speletajs.iegutVardu() : speletajs.iegutVardu();
}

void Spele::izveidotProfilu()
{
    cout << "> COOK TO PERFECTION <\n\n";
    cout << "Laipni lūdzam! Cook to Perfection ir C++ valodā izstrādāta teksta gatavošanas spēle, kurā tev jāpagatavo dažādas receptes, izpildot dažādus gatavošanas soļus!\n";

    string vards;
    while (vards.empty())
    {
        cout << "Ievadi savu vārdu: ";
        vards = ielasitTekstu();
        for (char& c : vards) if (c == ';') c = ' ';
    }

    speletajs.iestatitVardu(vards);
    failuParvaldnieks.saglabatSpeletaju(speletajs);
}

void Spele::saktSpeli()
{
    if (!failuParvaldnieks.ieladetSpeletaju(speletajs)) izveidotProfilu();
    if (!failuParvaldnieks.ieladetReceptes(receptes)) {
        cout << "Speli nevar uzsakt bez derigiem recepsu datiem.\n";
        return;
    }
    parbauditProgresu();

    bool darbojas = true;
    while (darbojas)
    {
        raditIzvelni();
        int izvele = ielasitVeselu(1, 2);
        if (izvele == 1) receptuIzvelne();
        else { izietNoSpeles(); darbojas = false; }
    }
}

void Spele::raditIzvelni()
{
    cout << "\n> COOK TO PERFECTION < \n\n";
    cout << "Laipni lūdzam, " << uzruna() << "!\n\n";
    cout << "1. Apskatīt receptes\n";
    cout << "2. Iziet no spēles\n";
    cout << "Tava izvēle: ";
}

void Spele::receptuIzvelne()
{
    bool atpakal = false;
    int skaits = (int)receptes.size();

    while (!atpakal)
    {
        cout << "\nRECEPTES\n\n";
        for (int i = 0; i < skaits; i++)
        {
            cout << i + 1 << ". " << receptes[i].iegutNosaukumu() << " – " << receptes[i].iegutGrutibu() << " – ";
            if (receptes[i].irAtbloketa())
            {
                cout << "Atbloķēta – Labākais rezultāts: " << receptes[i].iegutLabakoRezultatu() << "%\n";
            }
            else
            {
                cout << "Bloķēta!\n";
            }
        }
        cout << skaits + 1 << ". Atpakaļ uz galveno izvēlni\n";
        cout << "Tava izvēle: ";

        int izvele = ielasitVeselu(1, skaits + 1);
        if (izvele == skaits + 1) atpakal = true;
        else if (!receptes[izvele - 1].irAtbloketa()) cout << "Šī recepte vēl ir bloķēta.\n";
        else speletRecepti(izvele - 1);
    }
}

void Spele::speletRecepti(int indekss)
{
    Recepte& recepte = receptes[indekss];
    const vector<string>& soli = recepte.iegutSoli();
    int kopaSoli = static_cast<int>(soli.size());
    int veiksmigiSoli = 0;

    cout << "\nGatavojam: " << recepte.iegutNosaukumu() << "\n";

    for (int i = 0; i < kopaSoli; i++)
    {
        cout << "\nSolis " << i + 1 << " no " << kopaSoli << "\n";
        vector<string> dalas = sadalit(soli[i], ';');
        bool veiksmigs = dalas[0] == "A"
            ? minispeles.speletAtbilzuIzveli(dalas[1], sadalit(dalas[2], '|'), stoi(dalas[3]))
            : dalas[0] == "B"
                ? minispeles.speletLaikaIzaicinajumu(dalas[1], dalas[2], stod(dalas[3]), stod(dalas[4]))
                : minispeles.speletSastavdaluDaudzumu(dalas[1], sadalit(dalas[2], '|'), stod(dalas[3]));
        if (veiksmigs) ++veiksmigiSoli;
    }

    int kvalitate = veiksmigiSoli * 100 / kopaSoli;

    cout << "\nRecepte pabeigta!\n";
    cout << "Veiksmīgi soļi: " << veiksmigiSoli << " no " << kopaSoli << "\n";
    cout << "Izpildes kvalitāte: " << kvalitate << "%\n";

    if (kvalitate < 50) {
        cout << "Recepte neizdevās. Nākamā recepte paliek bloķēta, mēģini vēlreiz!\n";
    } else if (kvalitate < 100) {
        cout << "Recepte veiksmīga! Labs darbs, " << uzruna() << "!\n";
    } else {
        cout << "Recepte pagatavota perfekti! Tu esi izcils/a, " << uzruna() << "!\n";
    }

    bool nakamaBijaAtbloketa = indekss + 1 >= static_cast<int>(receptes.size()) || receptes[indekss + 1].irAtbloketa();
    recepte.atjauninatStatistiku(kvalitate);
    parbauditProgresu();

    if (!nakamaBijaAtbloketa && receptes[indekss + 1].irAtbloketa())
    {
        cout << "Atbloķēta jauna recepte: " << receptes[indekss + 1].iegutNosaukumu() << "!\n";
    }
}

void Spele::parbauditProgresu()
{
    if (receptes.empty()) return;
    for (size_t i = 0; i + 1 < receptes.size(); i++)
        if (receptes[i].iegutLabakoRezultatu() >= 50) receptes[i + 1].atbloket();
    bool visasPerfektas = true;
    for (const Recepte& recepte : receptes)
        if (recepte.iegutLabakoRezultatu() < 100) { visasPerfektas = false; break; }

    if (visasPerfektas && !speletajs.irmeistarsPavars()) {
        speletajs.iestatitMeistaraStatusu(true);
        failuParvaldnieks.saglabatSpeletaju(speletajs);

        cout << "\nApsveicam, Chef " << speletajs.iegutVardu() << "!\n\n";
        cout << "Tu esi apguvis/apguvusi visas trīs receptes\n";
        cout << "ar nevainojamu precizitāti.\n\n";
        cout << "Tu oficiāli esi kļuvis/kļuvusi par Master Chef!\n\n";
        cout << "Laiks svinēt!\n";
    }

    failuParvaldnieks.saglabatProgresu(receptes);
}

void Spele::izietNoSpeles()
{
    failuParvaldnieks.saglabatProgresu(receptes);
    failuParvaldnieks.saglabatSpeletaju(speletajs);
    cout << "\nPaldies par spēli, " << uzruna() << "! Uz redzēšanos!\n";
}

int main()
{
    Spele spele;
    spele.saktSpeli();
    return 0;
}