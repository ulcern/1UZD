#include "skaiciavimai.h"

//sort naudoja šias funkcijas 2 stud. palyginti: true, jei a turi eiti pries b.
//Jei vardai vienodi, lyginamos pavardes (ir atvirkščiai).
bool Pagal_varda(const Studentas &a, const Studentas &b){
    if(a.vardas!=b.vardas)
        return a.vardas<b.vardas;
    return a.pavarde<b.pavarde;
}

bool Pagal_pavarde(const Studentas &a, const Studentas &b){
    if(a.pavarde!=b.pavarde)
        return a.pavarde<b.pavarde;
    return a.vardas<b.vardas;
}

//Rikiuojama didėjimo tvarka pagal galutinį balą (vidurkį): mažiausias balas pirmas.
bool Pagal_galutini(const Studentas &a, const Studentas &b){
    return a.galutinis<b.galutinis;
}

void Rikiuoti(vector <Studentas> &Grupe, int rikiuoti){
    if(rikiuoti==1)
        sort(Grupe.begin(), Grupe.end(), Pagal_varda);
    else if(rikiuoti==2)
        sort(Grupe.begin(), Grupe.end(), Pagal_pavarde);
    else if(rikiuoti==4)
        sort(Grupe.begin(), Grupe.end(), Pagal_galutini);
    //3 - nerikiuojam
}

//list elementai atmintyje nėra vienas šalia kito, todėl std::sort netinka.
//list::sort() rikiuoja perjungdamas rodykles tarp mazgų, o ne kopijuodamas pačius studentus.
void Rikiuoti(list <Studentas> &Grupe, int rikiuoti){
    if(rikiuoti==1)
        Grupe.sort(Pagal_varda);
    else if(rikiuoti==2)
        Grupe.sort(Pagal_pavarde);
    else if(rikiuoti==4)
        Grupe.sort(Pagal_galutini);
}

//Pažymiai perduodami kopija, todėl studento tikri pažymiai yra surikiuojami tik skaičiuojant medianą, o ne išsaugomi surikiuoti.
float Rask_mediana(vector <int> paz){
    float mediana;
    sort(paz.begin(), paz.end());
    if(paz.size()%2==0)
        mediana=(float(paz[(paz.size()/2)-1])+float(paz[paz.size()/2]))/2;
    else
        mediana=float(paz[(paz.size()/2)]);
    return mediana;
}

//v0.3: galutinis balas skaičiuojamas vienoje vietoje (anksčiau tas pats kodas kartojosi 4 kartus).
//Jei nd pažymių nėra, namų darbų dalis=0, todėl galutinis=0.6*egz.
void Skaiciuoti_galutini(Studentas &S){
    if(S.paz.empty()){
        S.galutinis=S.egz*0.6;
        S.mediana=S.egz*0.6;
        return;
    }
    int sum=0;
    for(int p:S.paz)
        sum+=p;
    S.galutinis=double(sum)/double(S.paz.size())*0.4+S.egz*0.6;
    S.mediana=Rask_mediana(S.paz)*0.4+S.egz*0.6;
}

//Studentai padalinami į dvi grupes: galutinis < 5.0 - vargsiukai, galutinis >= 5.0 - kietiakiai.
//Lyginamas galutinis balas, skaičiuotas su vidurkiu (galutinis).
//Grupe perduodama per const &, todėl ji nekopijuojama ir nepakeičiama.
void Padalinti(const vector <Studentas> &Grupe, vector <Studentas> &vargsiukai, vector <Studentas> &kietiakiai){
    for(const auto &S:Grupe){
        if(S.galutinis<5.0)
            vargsiukai.push_back(S);
        else
            kietiakiai.push_back(S);
    }
}
