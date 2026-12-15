//Darbas su failais: generavimas, skaitymas, rašymas ir sugeneruotų failų dalijimas.
#pragma once
#include "Studentas.h"
#include "ivedimas.h" //Tikrinti_pabaiga
#include "skaiciavimai.h" //Skaiciuoti_galutini, Rikiuoti, Padalinti

void Generuoti_faila(int kiekis, int nd_sk); //sukuria studentai<kiekis>.txt su atsitiktiniais pažymiais
Laikai Testuoti_faila(int kiekis, int rikiuoti); //vieno failo testas: skaitymas, rikiavimas, dalijimas, 2 failai (kiekvienas žingsnis matuojamas)

//v0.3: template: studentai pridedami į vector arba list (push_back turi abu konteineriai).
template <typename Konteineris>
void Skaityti_faila(Konteineris &Grupe){
    string failo_vardas;
    std::ifstream F;
    //Jei failo nėra randam dar kartą arba grįžtam į meniu.
    while(true){
        cout<<"Iveskite failo varda (pvz.: kursiokai.txt studentai100000.txt, studentai10000.txt, studentai1000000.txt): ";
        cin>>failo_vardas;
        Tikrinti_pabaiga();
        F.open(failo_vardas);
        if(F)
            break;
        F.clear();
        int toliau;
        cout<<"Failo '"<<failo_vardas<<"' ,deja, nepavyko atidaryti. Bandyti dar karta (1) ar grizti i meniu (2)? ";
        while(!(cin>>toliau)||(toliau!=1&&toliau!=2)){
            Tikrinti_pabaiga();
            cout<<"Skaicius neteisingai ivestas (galima ivesti tik 1 arba 2). Prasau bandykite dar karta: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
        }
        if(toliau==2)
            return;
    }

    string eilute;
    getline(F, eilute); //pirma eilute yra anstraste, todėl ją galima praleisti. 
    int nuskaityta=0;
    while(getline(F, eilute)){
        std::istringstream E(eilute);
        Studentas Pirmas;
        if(!(E>>Pirmas.vardas>>Pirmas.pavarde)) //tuscia eilute, todėl praleidziam
            continue;
        string zodis;
        while(E>>zodis){
            std::istringstream sk(zodis);
            int laikinas_paz;
            char liko;
            //tinka tik sveikasis skaicius nuo 1 iki 10 (duh)
            if(sk>>laikinas_paz&&!(sk>>liko)&&laikinas_paz>=1&&laikinas_paz<=10)
                Pirmas.paz.push_back(laikinas_paz);
            else
                cout<<Pirmas.vardas<<" "<<Pirmas.pavarde<<": netinkamas pazymys '"<<zodis<<"' praleistas."<<endl;
        }
        if(Pirmas.paz.empty()){
            cout<<Pirmas.vardas<<" "<<Pirmas.pavarde<<": nera pazymiu, studentas praleistas."<<endl;
            continue;
        }
        //paskutinis sk. eiluteje yra egzaminas, o likę nd
        Pirmas.egz=Pirmas.paz.back();
        Pirmas.paz.pop_back();
        Skaiciuoti_galutini(Pirmas);
        Grupe.push_back(Pirmas);
        nuskaityta++;
    }
    F.close();
    cout<<"Is failo nuskaityta studentu: "<<nuskaityta<<endl;
}

//Skaito sugeneruotą failą, kurio vardas jau žinomas (nereikia klausti naudotojo).
//Sugeneruotuose failuose visi pažymiai teisingi, todėl skaičius skaitom tiesiai į int (greičiau nei kiekvieną žodį tikrinti).
template <typename Konteineris>
void Skaityti_sugeneruota(string failo_vardas, Konteineris &Grupe){
    std::ifstream F(failo_vardas);
    if(!F){
        cout<<"Failo "<<failo_vardas<<" nera. Pirma ji sugeneruokite (meniu 5)."<<endl;
        return;
    }
    string eilute;
    getline(F, eilute); //antraštė praleidžiama
    while(getline(F, eilute)){
        std::istringstream E(eilute);
        Studentas Pirmas;
        if(!(E>>Pirmas.vardas>>Pirmas.pavarde))
            continue;
        int laikinas_paz;
        while(E>>laikinas_paz)
            Pirmas.paz.push_back(laikinas_paz);
        if(Pirmas.paz.empty())
            continue;
        //paskutinis sk. eilutėje yra egzaminas, o likę nd
        Pirmas.egz=Pirmas.paz.back();
        Pirmas.paz.pop_back();
        Skaiciuoti_galutini(Pirmas);
        Grupe.push_back(Pirmas);
    }
    F.close();
}

//Rezultatai įkeliami į nurodytą failą (tokia pat lentelė kaip ekrane).
//v0.3: šablonas, todėl tinka ir vector, ir list.
//Ta pati funkcija naudojama rezultatai.txt, vargsiukai<kiekis>.txt ir kietiakiai<kiekis>.txt failams.
template <typename Konteineris>
void Rasyti_faila(const Konteineris &Grupe, string spr, string failo_vardas){
    //Kaip pirma daryti: visa lentelė pirma surašoma į buferį (atmintyje), o į failą įrašoma vienu kartu.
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
