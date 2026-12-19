#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

vector<string> sadalit(const string& teksts, char atdalitajs)
{
    vector<string> dalas;
    string dala;
    stringstream plusma(teksts);
    while (getline(plusma, dala, atdalitajs)) dalas.push_back(dala);
    return dalas;
}

int ielasitVeselu(int min, int max)
{
    int skaitlis;
    while (true)
    {
        if (cin >> skaitlis && skaitlis >= min && skaitlis <= max)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return skaitlis;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ievadi skaitli no " << min << " līdz " << max << ": ";
    }
}

class Speletajs
{
private:
    string vards;

public:
    Speletajs() : vards("Šefpavārs") {}

    const string& iegutVardu() const { return vards; }
    void iestatitVardu(const string& jaunsVards) { vards = jaunsVards; }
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
    Recepte(int jaunsId, const string& jaunsNosaukums, const string& jaunaGrutiba)
        : id(jaunsId), nosaukums(jaunsNosaukums), grutiba(jaunaGrutiba),
          atbloketa(false), labakaisRezultats(0), meginajumi(0) {}

    int iegutId() const { return id; }
    const string& iegutNosaukumu() const { return nosaukums; }
    const string& iegutGrutibu() const { return grutiba; }
    bool irAtbloketa() const { return atbloketa; }
    int iegutLabakoRezultatu() const { return labakaisRezultats; }
    int iegutMeginajumus() const { return meginajumi; }
    const vector<string>& iegutSoli() const { return soli; }

    void pievienotSoli(const string& solis) { soli.push_back(solis); }
    void atbloket() { atbloketa = true; }

    void atjauninatStatistiku(int rezultats)
    {
        ++meginajumi;
        if (rezultats > labakaisRezultats) labakaisRezultats = rezultats;
    }

    void iestatitProgresu(bool atbloketaStatuss, int rezultats, int meginajumuSkaits)
    {
        atbloketa = atbloketaStatuss;
        labakaisRezultats = rezultats;
        meginajumi = meginajumuSkaits;
    }
};

class Minispeles
{
public:
    bool speletAtbilzuIzveli(const string& jautajums, const vector<string>& varianti, int pareizais)
    {
        cout << jautajums << "\n";
        for (size_t i = 0; i < varianti.size(); ++i)
            cout << i + 1 << ". " << varianti[i] << "\n";

        cout << "Tava izvēle: ";
        int izvele = ielasitVeselu(1, static_cast<int>(varianti.size()));
        if (izvele == pareizais)
        {
            cout << "Pareizi!\n";
            return true;
        }

        cout << "Nepareizi. Pareizā atbilde: " << varianti[pareizais - 1] << "\n";
        return false;
    }

    bool speletSastavdaluDaudzumu(const string& jautajums,
                                  const vector<string>& varianti, double pareizais)
    {
        cout << jautajums << "\nVarianti: ";
        for (size_t i = 0; i < varianti.size(); ++i)
            cout << varianti[i] << (i + 1 < varianti.size() ? ", " : "");

        cout << "\nIevadi daudzumu: ";
        double atbilde;
        while (!(cin >> atbilde))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ievadi skaitli: ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (fabs(atbilde - pareizais) < 0.001)
        {
            cout << "Pareizs daudzums!\n";
            return true;
        }
        cout << "Nepareizi. Pareizais daudzums: " << pareizais << "\n";
        return false;
    }

    bool speletLaikaIzaicinajumu(const string& jautajums, const string& vards,
                                 double sekundes, double pielaide)
    {
        cout << jautajums << "\n";
        cout << "Nospied Enter, lai sāktu, tad pēc " << sekundes
             << " sekundēm ieraksti \"" << vards << "\": ";
        string ievade;
        getline(cin, ievade);

        auto sakums = chrono::steady_clock::now();
        getline(cin, ievade);
        auto beigas = chrono::steady_clock::now();
        double pagajis = chrono::duration<double>(beigas - sakums).count();

        cout << fixed << setprecision(1) << "Pagāja " << pagajis << " sekundes.\n";
        cout << defaultfloat;
        return ievade == vards && fabs(pagajis - sekundes) <= pielaide;
    }
};

class FailuParvaldnieks
{
private:
    string recepsuFails;
    string progresaFails;

public:
    FailuParvaldnieks()
        : recepsuFails("dati/recepsu_dati.txt"), progresaFails("dati/progress.txt") {}

    bool ieladetReceptes(vector<Recepte>& receptes)
    {
        ifstream fails(recepsuFails);
        if (!fails.is_open()) return false;

        receptes.clear();
        string rinda;
        while (getline(fails, rinda))
        {
            vector<string> dalas = sadalit(rinda, ';');
            if (!dalas.empty() && dalas[0] == "R")
            {
                receptes.emplace_back(stoi(dalas[1]), dalas[2], dalas[3]);
            }
            else if (!receptes.empty())
            {
                receptes.back().pievienotSoli(rinda);
            }
        }

        ieladetProgresu(receptes);
        if (!receptes.empty()) receptes[0].atbloket();
        return !receptes.empty();
    }

    void ieladetProgresu(vector<Recepte>& receptes)
    {
        ifstream fails(progresaFails);
        if (!fails.is_open()) return;

        string rinda;
        while (getline(fails, rinda))
        {
            vector<string> dalas = sadalit(rinda, ';');
            if (dalas.size() < 4) continue;

            int id = stoi(dalas[0]);
            for (Recepte& recepte : receptes)
            {
                if (recepte.iegutId() == id)
                {
                    recepte.iestatitProgresu(stoi(dalas[1]) == 1,
                                             stoi(dalas[2]), stoi(dalas[3]));
                }
            }
        }
    }

    void saglabatProgresu(const vector<Recepte>& receptes)
    {
        ofstream fails(progresaFails);
        if (!fails.is_open())
        {
            cout << "Neizdevās saglabāt progresu.\n";
            return;
        }

        for (const Recepte& recepte : receptes)
        {
            fails << recepte.iegutId() << ";"
                  << (recepte.irAtbloketa() ? 1 : 0) << ";"
                  << recepte.iegutLabakoRezultatu() << ";"
                  << recepte.iegutMeginajumus() << "\n";
        }
    }
};

class Spele
{
private:
    Speletajs speletajs;
    vector<Recepte> receptes;
    FailuParvaldnieks faili;
    Minispeles minispeles;

    void paraditReceptes()
    {
        for (size_t i = 0; i < receptes.size(); ++i)
        {
            cout << i + 1 << ". " << receptes[i].iegutNosaukumu()
                 << " - " << receptes[i].iegutGrutibu() << " - ";
            if (receptes[i].irAtbloketa())
                cout << "Atbloķēta, labākais: "
                     << receptes[i].iegutLabakoRezultatu() << "%\n";
            else
                cout << "Bloķēta\n";
        }

        cout << receptes.size() + 1 << ". Atpakaļ\nIzvēle: ";
        int izvele = ielasitVeselu(1, static_cast<int>(receptes.size()) + 1);
        if (izvele <= static_cast<int>(receptes.size()))
        {
            if (!receptes[izvele - 1].irAtbloketa())
                cout << "Šī recepte vēl ir bloķēta.\n";
            else
                speletRecepti(izvele - 1);
        }
    }

    bool speletSoli(const string& solis)
    {
        vector<string> dalas = sadalit(solis, ';');
        if (dalas[0] == "A")
            return minispeles.speletAtbilzuIzveli(
                dalas[1], sadalit(dalas[2], '|'), stoi(dalas[3]));
        if (dalas[0] == "B")
            return minispeles.speletLaikaIzaicinajumu(
                dalas[1], dalas[2], stod(dalas[3]), stod(dalas[4]));
        return minispeles.speletSastavdaluDaudzumu(
            dalas[1], sadalit(dalas[2], '|'), stod(dalas[3]));
    }

    void speletRecepti(int indekss)
    {
        Recepte& recepte = receptes[indekss];
        int veiksmigi = 0;
        const vector<string>& soli = recepte.iegutSoli();

        cout << "\nGatavojam: " << recepte.iegutNosaukumu() << "\n";
        for (size_t i = 0; i < soli.size(); ++i)
        {
            cout << "\nSolis " << i + 1 << " no " << soli.size() << "\n";
            if (speletSoli(soli[i])) ++veiksmigi;
        }

        int rezultats = soli.empty() ? 0 : veiksmigi * 100 / static_cast<int>(soli.size());
        cout << "\nIzpildes kvalitāte: " << rezultats << "%\n";
        recepte.atjauninatStatistiku(rezultats);

        if (rezultats >= 50 && indekss + 1 < static_cast<int>(receptes.size()))
            receptes[indekss + 1].atbloket();

        faili.saglabatProgresu(receptes);
    }

public:
    bool sakt()
    {
        cout << "COOK TO PERFECTION\nIevadi savu vārdu: ";
        string vards;
        getline(cin, vards);
        if (!vards.empty()) speletajs.iestatitVardu(vards);

        if (!faili.ieladetReceptes(receptes))
        {
            cout << "Neizdevās ielādēt receptes no datu faila.\n";
            return false;
        }

        bool darbojas = true;
        while (darbojas)
        {
            cout << "\nLaipni lūdzam, " << speletajs.iegutVardu() << "!\n";
            cout << "1. Receptes\n2. Iziet\nIzvēle: ";
            int izvele = ielasitVeselu(1, 2);
            if (izvele == 1) paraditReceptes();
            else darbojas = false;
        }

        faili.saglabatProgresu(receptes);
        cout << "Paldies par spēli!\n";
        return true;
    }
};

int main()
{
    Spele spele;
    spele.sakt();
    return 0;
}