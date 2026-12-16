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


//1 strategija (tokia buvo v0.1-v0.3): bendras konteineris studentai<kiekis> nekeičiamas, studentai NUKOPIJUOJAMI į du naujus.
//Tas pats studentas atmintyje yra du kartus (Grupe + vargsiukai arba kietiakiai), todėl atminties reikia apie 2 kartus daugiau.
template <typename Konteineris>
void Strategija1(const Konteineris &Grupe, Konteineris &vargsiukai, Konteineris &kietiakiai){
    for(const auto &S:Grupe){
        if(S.galutinis<5.0)
            vargsiukai.push_back(S);
        else
            kietiakiai.push_back(S);
    }
}

