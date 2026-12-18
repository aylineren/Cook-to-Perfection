#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

class Speletajs{
private:
    string vards;
    int dzimums;
    bool meistarsPavars;

public:
    Speletajs();

    string iegutVardu() const;
    int iegutDzimumu() const;
    bool irMeistarsPavars() const;

    void iestatitVardu(const string& jaunsVards);
    void iestatitDzimumu(int jaunsDzimums);
    string izvelietPecDzimuma(const string& sieviete, const string& viriesis) const;
};

class Recepte
{
private:
    int id;
    string nosaukums;
    bool atbloketa;
    vector<string> soli;

public:
    Recepte(int jaunsId, const string& jaunsNosaukums, const string& jaunaGrutiba);

    int iegutId() const;
    string iegutNosaukumu() const;
    bool irAtbloketa() const;
    vector<string> iegutSoli() const;

    void pievienotSoli(const string& solis);
    void atbloket();
    void iestatitProgresu(bool jaunaAtbloketa);
};

//class spele?

int main()
{
    return 0;
}