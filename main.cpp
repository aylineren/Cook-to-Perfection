#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Speletajs
{
private:
    string vards;
    bool meistarsPavars;

public:
    Speletajs() : vards("Šefpavārs"), meistarsPavars(false) {}

    string iegutVardu() const { return vards; }
    bool irMeistarsPavars() const { return meistarsPavars; }
    void iestatitVardu(const string& jaunsVards) { vards = jaunsVards; }
    void iestatitMeistaraStatusu(bool statuss) { meistarsPavars = statuss; }
};

class Recepte
{
private:
    int id;
    string nosaukums;
    string grutiba;
    bool atbloketa;
    int labakaisRezultats;
    vector<string> jautajumi;
    vector<string> atbildes;

public:
    Recepte(int jaunsId, const string& jaunsNosaukums, const string& jaunaGrutiba)
        : id(jaunsId), nosaukums(jaunsNosaukums), grutiba(jaunaGrutiba),
          atbloketa(false), labakaisRezultats(0) {}

    int iegutId() const { return id; }
    string iegutNosaukumu() const { return nosaukums; }
    string iegutGrutibu() const { return grutiba; }
    bool irAtbloketa() const { return atbloketa; }
    int iegutLabakoRezultatu() const { return labakaisRezultats; }

    void pievienotJautajumu(const string& jautajums, const string& atbilde)
    {
        jautajumi.push_back(jautajums);
        atbildes.push_back(atbilde);
    }

    void atbloket() { atbloketa = true; }

    int spelet()
    {
        int pareizi = 0;
        for (size_t i = 0; i < jautajumi.size(); i++)
        {
            string ievade;
            cout << jautajumi[i] << "\nAtbilde: ";
            getline(cin, ievade);

            if (ievade == atbildes[i])
            {
                cout << "Pareizi!\n";
                ++pareizi;
            }
            else
            {
                cout << "Nepareizi. Pareizā atbilde: " << atbildes[i] << "\n";
            }
        }

        if (!jautajumi.empty())
        {
            int rezultats = pareizi * 100 / static_cast<int>(jautajumi.size());
            if (rezultats > labakaisRezultats) labakaisRezultats = rezultats;
            return rezultats;
        }
        return 0;
    }
};

class Spele
{
private:
    Speletajs speletajs;
    vector<Recepte> receptes;

    void izveidotReceptes()
    {
        Recepte pirma(1, "Pankūkas", "Vieglā");
        pirma.pievienotJautajumu("Kāda sastāvdaļa padara pankūku mīklu šķidrāku?", "piens");
        pirma.pievienotJautajumu("Ko izmanto pannas ieziešanai?", "eļļa");
        pirma.atbloket();
        receptes.push_back(pirma);

        Recepte otra(2, "Dārzeņu zupa", "Vidējā");
        otra.pievienotJautajumu("Kādā traukā parasti vāra zupu?", "katlā");
        otra.pievienotJautajumu("Ko pievieno zupai, lai tā būtu sāļāka?", "sāls");
        receptes.push_back(otra);
    }

    void paraditReceptes()
    {
        cout << "\nReceptes:\n";
        for (size_t i = 0; i < receptes.size(); i++)
        {
            cout << i + 1 << ". " << receptes[i].iegutNosaukumu()
                 << " (" << receptes[i].iegutGrutibu() << ") - ";
            if (receptes[i].irAtbloketa())
                cout << "Labākais rezultāts: " << receptes[i].iegutLabakoRezultatu() << "%\n";
            else
                cout << "Bloķēta\n";
        }

        cout << "Izvēlies recepti (0, lai atgrieztos): ";
        int izvele;
        if (!(cin >> izvele))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Lūdzu, ievadi skaitli.\n";
            return;
        }
        cin.ignore(10000, '\n');

        if (izvele == 0) return;
        if (izvele < 1 || izvele > static_cast<int>(receptes.size()))
        {
            cout << "Šādas receptes nav.\n";
            return;
        }

        Recepte& recepte = receptes[izvele - 1];
        if (!recepte.irAtbloketa())
        {
            cout << "Šī recepte vēl ir bloķēta.\n";
            return;
        }

        cout << "\nGatavojam: " << recepte.iegutNosaukumu() << "\n";
        int rezultats = recepte.spelet();
        cout << "Rezultāts: " << rezultats << "%\n";

        if (rezultats >= 50 && izvele < static_cast<int>(receptes.size()))
            receptes[izvele].atbloket();
    }

public:
    Spele() { izveidotReceptes(); }

    void sakt()
    {
        cout << "COOK TO PERFECTION\n";
        cout << "Ievadi savu vārdu: ";
        string vards;
        getline(cin, vards);
        if (!vards.empty()) speletajs.iestatitVardu(vards);

        bool darbojas = true;
        while (darbojas)
        {
            cout << "\nLaipni lūdzam, " << speletajs.iegutVardu() << "!\n";
            cout << "1. Apskatīt receptes\n";
            cout << "2. Iziet\n";
            cout << "Izvēle: ";

            int izvele;
            if (!(cin >> izvele))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Lūdzu, ievadi skaitli.\n";
                continue;
            }
            cin.ignore(10000, '\n');

            if (izvele == 1) paraditReceptes();
            else if (izvele == 2) darbojas = false;
            else cout << "Šādas izvēlnes iespējas nav.\n";
        }

        cout << "Paldies par spēli!\n";
    }
};

int main()
{
    Spele spele;
    spele.sakt();
    return 0;
}