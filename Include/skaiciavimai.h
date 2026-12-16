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
//v1.0: 2 strategijai yra rikiavimas pagal galutinį balą mažėjančiai (geriausi pradžioje, vargsiukai gale).
bool Pagal_galutini_mazejant(const Studentas &a, const Studentas &b);
void Rikiuoti_mazejant(vector <Studentas> &Grupe);
void Rikiuoti_mazejant(list <Studentas> &Grupe);

//v1.0: sąlyga, pagal kurią studentas yra kietiakas. Naudojama visuose algoritmuose (partition, remove_if...).
inline bool Kietiakas(const Studentas &S){ return S.galutinis>=5.0; }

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

//2 strategija: sukursiu tik 1 naują konteinerį (vargsiukai).
//1. Studentai surikiuojami pagal galutinį balą mažėjančiai, todėl visi vargsiukai atsiduria !!!GALE. Tuomet 
//vargsiukai imami iš galo: perkeliami į vargsiukai ir ištrinami su pop_back().
//Grupe lieka tik kietiakiai, kiekvienas studentas atmintyje tik vieną kartą.
//Pabaigoje abi grupės vėl surikiuojamos pagal naudotojo pasirinkimą, nes rikiavimas pagal balą tvarką pakeitė.
template <typename Konteineris>
void Strategija2(Konteineris &Grupe, Konteineris &vargsiukai, int rikiuoti){
    Rikiuoti_mazejant(Grupe);
    while(!Grupe.empty()&&Grupe.back().galutinis<5.0){
        vargsiukai.push_back(std::move(Grupe.back())); //move - studentas nekopijuojamas, o perkeliamas
        Grupe.pop_back(); //ištrinamas paskutinis
    }
    Rikiuoti(Grupe, rikiuoti); //grąžinama naudotojo pasirinkta tvarka
    Rikiuoti(vargsiukai, rikiuoti);
}

//3 strategija: 2 strategija (vienas naujas konteineris), bet vietoj rikiavimo ir trynimo po vieną - efektyvus algoritmas.
//std::stable_partition perkelia kietiakius į pradžią, vargsiukus į galą ir grąžina ribą tarp jų.
//"stable" - išlieka naudotojo pasirinktas rikiavimas (pagal vardą/pavardę) abiejose grupėse.
//Tada vargsiukai perkeliami (move) į naują konteinerį ir iš Grupe ištrinami VIENU erase() kvietimu.
//Veikia ir su vector, ir su list (stable_partition reikia tik dvikrypčių iteratorių).
template <typename Konteineris>
void Strategija3(Konteineris &Grupe, Konteineris &vargsiukai){
    auto riba=std::stable_partition(Grupe.begin(), Grupe.end(), Kietiakas);
    vargsiukai.assign(std::make_move_iterator(riba), std::make_move_iterator(Grupe.end()));
    Grupe.erase(riba, Grupe.end());
}
