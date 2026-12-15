//Darbas su failais: generavimas, skaitymas, rašymas ir sugeneruotų failų dalijimas.
#pragma once
#include "Studentas.h"
#include "ivedimas.h" //Tikrinti_pabaiga
#include "skaiciavimai.h" //Skaiciuoti_galutini, Rikiuoti, Padalinti

void Generuoti_faila(int kiekis, int nd_sk); //sukuria studentai<kiekis>.txt su atsitiktiniais pažymiais
void Skaityti_faila(vector <Studentas> &Grupe); //studentai nuskaitomi iš failo ir pridedami į Grupe
void Skaityti_sugeneruota(string failo_vardas, vector <Studentas> &Grupe); //nuskaito sugeneruotą failą (be klausimų)
Laikai Testuoti_faila(int kiekis, int rikiuoti); //vieno failo testas: skaitymas, rikiavimas, dalijimas, 2 failai (kiekvienas žingsnis matuojamas)


//v0.3: Template todėl tinka ir vector, ir list.
template <typename Konteineris>
void Rasyti_faila(const Konteineris &Grupe, string spr, string failo_vardas){
    //Kaip pernai: visa lentelė pirma surašoma į buferį (atmintyje), o į failą įrašoma vienu kartu.
    //Taip failas neliečiamas po kiekvienos eilutės, todėl dideli failai įrašomi daug greičiau.
    std::stringstream B;
    if(spr=="vidurki"){
        B<<setw(20)<<left<<"Vardas"<<setw(20)<<left<<"Pavarde"<<setw(18)<<left<<"Galutinis (Vid.)"<<endl;
        for(int i=0; i<58; i++){
            B<<"-";
        }
    }
    else if(spr=="mediana"){
        B<<setw(20)<<left<<"Vardas"<<setw(20)<<left<<"Pavarde"<<setw(18)<<left<<"Galutinis (Med.)"<<endl;
        for(int i=0; i<58; i++){
            B<<"-";
        }
    }
    else{ //abu
        B<<setw(20)<<left<<"Vardas"<<setw(20)<<left<<"Pavarde"<<setw(18)<<left<<"Galutinis (Vid.)"<<setw(18)<<left<<"Galutinis (Med.)"<<endl;
        for(int i=0; i<76; i++){
            B<<"-";
        }
    }
    B<<endl;
    for(const auto &Past:Grupe){
        B<<setw(20)<<left<<Past.vardas<<setw(20)<<left<<Past.pavarde;
        if(spr=="vidurki"||spr=="abu")
            B<<setw(18)<<left<<fixed<<setprecision(2)<<Past.galutinis;
        if(spr=="mediana"||spr=="abu")
            B<<setw(18)<<left<<fixed<<setprecision(2)<<Past.mediana;
        B<<endl;
    }
    std::ofstream R(failo_vardas);
    if(!R){
        cout<<"Nepavyko sukurti failo "<<failo_vardas<<endl;
        return;
    }
    R<<B.str(); //visas buferis į failą vienu kartu
    R.close();
    cout<<"Rezultatai irasyti i faila "<<failo_vardas<<endl;
}
