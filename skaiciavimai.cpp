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
