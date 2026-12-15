//Mediana, palyginimo funkcijos rikiavimui ir dalijimas į dvi grupes.
#pragma once
#include "Studentas.h"

float Rask_mediana(vector <int> paz);
void Skaiciuoti_galutini(Studentas &S); //apskaičiuoja galutinį balą su vidurkiu ir su mediana
bool Pagal_varda(const Studentas &a, const Studentas &b); //rikiavimui pagal vardą
bool Pagal_pavarde(const Studentas &a, const Studentas &b); //rikiavimui pagal pavardę
bool Pagal_galutini(const Studentas &a, const Studentas &b); //rikiavimui pagal galutinį balą
//v0.3: rikiavimas pagal pasirinkimą (1-vardas, 2-pavardė, 3-nerikiuoti, 4-galutinis).
//Dvi perkrautos funkcijos, nes std::sort veikia tik su vector (reikia atsitiktinės prieigos iteratorių),
//o list turi savo nario funkciją list::sort().
void Rikiuoti(vector <Studentas> &Grupe, int rikiuoti);
void Rikiuoti(list <Studentas> &Grupe, int rikiuoti);

//v0.3: template: tas pats kodas veikia ir su vector<Studentas>, ir su list<Studentas>.
//Šablonų kodas turi būti antraštėje (.h), nes kompiliatorius funkciją sukuria tik pamatęs, su kokiu tipu ji kviečiama.
//Studentai padalijami i 2 grupes kaip ir su v02. Grupe perduodama per const &, todėl ji nekopijuojama ir nepakeičiama.
template <typename Konteineris>
void Padalinti(const Konteineris &Grupe, Konteineris &vargsiukai, Konteineris &kietiakiai){
    for(const auto &S:Grupe){
        if(S.galutinis<5.0)
            vargsiukai.push_back(S);
        else
            kietiakiai.push_back(S);
    }
}
