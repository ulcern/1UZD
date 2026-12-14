//Kodas rašytas su Visual Studio Code programa.
//Lietuvių kalba naudojama tik komentarams, nes nenoriu, kad netyčia kodas užlūžtų.

//Kai testuoju ar kodas veikia:
//Kai per vs studio pasileidžiu terminalą darau g++ --version
//einu darau open ir select folder, kur kodas yra ir tada darau šitaip:
//g++ -std=c++17 -Wall Kodas4.cpp -o studentai.exe; .\studentai.exe

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm> //įvedame šitą, kai pradedame su mediana dirbti, nes reikia sort iš eilės 
#include <limits>
#include <random>

using std::cout;
using std::cin;
using std::endl;
using std::setw;
using std::string;
using std::vector;
using std::left;
using std::right;
using std::numeric_limits;
using std::streamsize;
using std::fixed;
using std::setprecision;


struct Studentas{
    string vardas;
    string pavarde;
    vector <int> paz; //pažymiai
    int egz; //egzaminas
    double galutinis;
    double mediana; //surikiuosime pažymius ir imsime vidurinį (lyginiu atveju bus dviejų vidurinių vidurkį).
    };

Studentas Stud_iv();
Studentas Stud_iv_atsitiktinai();
float Rask_mediana(vector <int> paz);

int main()
{
    vector <Studentas> Grupe;
    cout<<"Kiek yra studentu grupeje? ";
    int m;
    while(!(cin>>m)||m<0){
        cout<<"Duomuo neteisingai ivestas (galima ivesti tik sveikaji skaiciu, nemazesni uz 0). Prasau bandykite dar karta. Kiek studentu yra grupeje? ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }
    for(auto z=0; z<m; z++){
        int rasyti_paz_ranka_generuoti;
        cout<<"Ar pazymius ives pats zmogus (1) ar sugeneruoti kompiuteriui2 (2)? ";
        while(!(cin>>rasyti_paz_ranka_generuoti)||(rasyti_paz_ranka_generuoti!=1&&rasyti_paz_ranka_generuoti!=2)){
            cout<<"Duomuo neteisingai ivestas (galima ivesti tik 1 arba 2). Prasau bandykite dar karta: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
        }
        if(rasyti_paz_ranka_generuoti==1)
            Grupe.push_back(Stud_iv());
        else
            Grupe.push_back(Stud_iv_atsitiktinai());
    }
    string spr; //pasirinkimas: vidurki, mediana arba abu
    cout<<"Ka man isvesti: galutini vidurki/mediana/abu? ";
    cin>>spr;
    while(spr!="vidurki"&&spr!="mediana"&&spr!="abu"){
        cout<<"Duomuo neteisingai ivestas (galima pasirinkti tik: vidurki, mediana arba abu). Prasau bandykite dar karta: ";
        cin>>spr;
    }
    if(spr=="vidurki"){
        cout<<setw(12)<<left<<"Vardas"<<setw(20)<<left<<"Pavarde"<<setw(18)<<left<<"Galutinis (Vid.)"<<endl;
        for(int i=0; i<50; i++){
            cout<<"-";
        }
    }
    else if(spr=="mediana"){
        cout<<setw(12)<<left<<"Vardas"<<setw(20)<<left<<"Pavarde"<<setw(18)<<left<<"Galutinis (Med.)"<<endl;
        for(int i=0; i<50; i++){
            cout<<"-";
        }
    }
    else{ //abu
        cout<<setw(12)<<left<<"Vardas"<<setw(20)<<left<<"Pavarde"<<setw(18)<<left<<"Galutinis (Vid.)"<<setw(18)<<left<<"Galutinis (Med.)"<<endl;
        for(int i=0; i<68; i++){
            cout<<"-";
        }
    }
    cout<<endl;
    for(auto Past:Grupe){
        cout<<setw(12)<<left<<Past.vardas<<setw(20)<<left<<Past.pavarde;
        if(spr=="vidurki"||spr=="abu")
            cout<<setw(18)<<left<<fixed<<setprecision(2)<<Past.galutinis;
        if(spr=="mediana"||spr=="abu")
            cout<<setw(18)<<left<<fixed<<setprecision(2)<<Past.mediana;
        cout<<endl;
    }
    return 0;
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

Studentas Stud_iv(){
    int n, laikinas_paz, sum=0;
    float mediana;
    Studentas Pirmas;
    cout<<"Iveskite studento duomenis: "<<endl;
    cout<<"Vardas: "; cin>>Pirmas.vardas;
    cout<<"Pavarde: "; cin>>Pirmas.pavarde;
    cout<<"IVeskite "<<Pirmas.vardas<<" "<<Pirmas.pavarde<<" namu darbu pazymius (1-10). Noredami baigti juos vesti, iveskite 0."<<endl;
    while(true){ //pažymių sk. iš anksto idk rašom, kol įves 0
        cout<<"Pazymys nr. "<<Pirmas.paz.size()+1<<": ";
        while(!(cin>>laikinas_paz)||laikinas_paz<0||laikinas_paz>10){
            cout<<"Duomuo neteisingai ivestas (galima ivesti tik sveikaji skaiciu nuo 1 iki 10, arba 0, jei norima baigti). Pazymys nr. "<<Pirmas.paz.size()+1<<": ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        if(laikinas_paz==0) //0 reiškia paž įvedimo pabaigą
            break;
        Pirmas.paz.push_back(laikinas_paz);
        sum+=laikinas_paz;
    }
    n=Pirmas.paz.size(); //pažymių skaičius sužinomas tik baigus įvedimą
    cout<<"Iveskite "<<Pirmas.vardas<<" "<<Pirmas.pavarde<<" egzamino pazymi: ";
    while(!(cin>>Pirmas.egz)||Pirmas.egz<1||Pirmas.egz>10){
        cout<<"Duomuo neteisingai ivestas (galima ivesti tik sveikaji skaiciu nuo 1 iki 10). Iveskite egzamino pazymi: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    if(n!=0){
        Pirmas.galutinis=double(sum)/double(n)*0.4+Pirmas.egz*0.6;
        mediana=Rask_mediana(Pirmas.paz);
        Pirmas.mediana=mediana*0.4+Pirmas.egz*0.6;
    }
    else{ //studentas neturi nd pažymių: medianos skaičiuoti negalima, todėl namų darbų dalis=0 ir bus galutinis=0.6*egz
        Pirmas.galutinis=Pirmas.egz*0.6;
        Pirmas.mediana=Pirmas.egz*0.6;     
    }
    return Pirmas;
}

Studentas Stud_iv_atsitiktinai(){
    //mt19937 yra atsitiktiniu skaiciu generatorius, random_device duoda jam seed.
    //Be static kiekvienam studentui butu kuriamas naujas generatorius ir pazymiai galetu kartotis.
    static std::mt19937 gen(std::random_device{}());
//kiek-paz kiekis pazimys pats sk.
    std::uniform_int_distribution<int> kiek(0, 20), pazymys(1, 10);

    int n, laikinas_paz, sum=0;
    float mediana;
    Studentas Pirmas;
    cout<<"Iveskite studento duomenis: "<<endl;
    cout<<"Vardas: "; cin>>Pirmas.vardas;
    cout<<"Pavarde: "; cin>>Pirmas.pavarde;
    //Atsitiktinis pazymiu skaicius, todel n gali buti ir 0.
    n=kiek(gen);
    cout<<"Sugeneruoti pazymiai:";

    //Kiekviena pazymi sugeneruojame, idedame i vektoriu, pridedame prie sumos ir parodome ekrane.
    for(int a=0; a<n; a++){
        laikinas_paz=pazymys(gen);
        Pirmas.paz.push_back(laikinas_paz);
        sum+=laikinas_paz;
        cout<<" "<<laikinas_paz;
    }
    Pirmas.egz=pazymys(gen);
    cout<<endl<<"Egzaminas: "<<Pirmas.egz<<endl;

    if(n!=0){
        Pirmas.galutinis=double(sum)/double(n)*0.4+Pirmas.egz*0.6;
        mediana=Rask_mediana(Pirmas.paz);
        Pirmas.mediana=mediana*0.4+Pirmas.egz*0.6;
    }
    else{
        Pirmas.galutinis=Pirmas.egz*0.6;
        Pirmas.mediana=Pirmas.egz*0.6;
    }
    return Pirmas;
}
