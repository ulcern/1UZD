//Kodas rašytas su Visual Studio Code programa.
//Lietuvių kalba naudojama tik komentarams, nes nenoriu, kad netyčia kodas užlūžtų.

//Kai testuoju ar kodas veikia:
//Kai per vs studio pasileidžiu terminalą darau g++ --version
//einu darau open ir select folder, kur kodas yra ir tada darau šitaip:
//v0.2 refaktoringas: kodas išskaidytas į kelis .h ir .cpp failus, todėl kompiliuojami visi .cpp:
//g++ -std=c++17 -O2 -Wall main.cpp ivedimas.cpp skaiciavimai.cpp failai.cpp -o studentai.exe; .\studentai.exe

//Čia v0.2 paimu kodą iš v0.1 ir dirbu iš naujo su tuo ką turiu taigi, Kodas12.cpp tampa Kodas1.cpp, nes naujame folder dirbu su juo

#include "Studentas.h"
#include "ivedimas.h"
#include "skaiciavimai.h"
#include "failai.h"

int main()
{
    vector <Studentas> Grupe;
    int meniu;
    while(true){
        cout<<endl<<"MENIU (ivesta studentu: "<<Grupe.size()<<")"<<endl;
        cout<<"1 - ivesti studenta (pazymius rasyti ranka)"<<endl;
        cout<<"2 - ivesti studenta (pazymius sugeneruoti)"<<endl;
        cout<<"3 - nuskaityti studentus is failo"<<endl;
        cout<<"4 - baigti, parodyti rezultatus ir padalinti studentus i vargsiukus (<5.0) ir kietiakius (>=5.0)"<<endl;
        cout<<"5 - sugeneruoti studentu faila"<<endl;
        cout<<"6 - padalinti sugeneruotus failus i vargsiukus ir kietiakius"<<endl;
        cout<<"Pasirinkimas: ";
        while(!(cin>>meniu)||meniu<1||meniu>6){
            cout<<"Skaicius neteisingai ivestas (galima ivesti tik 1, 2, 3, 4, 5 arba 6). Prasau bandykite dar karta: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
        }
        if(meniu==1)
            Grupe.push_back(Stud_iv());
        else if(meniu==2)
            Grupe.push_back(Stud_iv_atsitiktinai());
        else if(meniu==3)
            Skaityti_faila(Grupe);
        else if(meniu==5){
            int kiekis, nd_sk;
            cout<<"Kiek studentu duomenu sugeneruoti? Iveskite skaiciu: 1000, 10000, 100000, 1000000, 10000000. Taip pat gali ivesti 0, jei nori sukurti visus 5 failus is karto : ";
            //tinka tik 0 arba 1000, 10000, 100000, 1000000, 10000000
            while(!(cin>>kiekis)||(kiekis!=0&&kiekis!=1000&&kiekis!=10000&&kiekis!=100000&&kiekis!=1000000&&kiekis!=10000000)){
                cout<<"Problema! Uzduotis praso, kad butu sugeneruoti failai su 1000, 10000, 100000, 1000000 arba 10000000 irasu. Pasirink ir ivesk viena is siu skaiciu (arba 0, jeigu nori, kad visi 5 failai butu sukurti is karto). Aciu:) ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
            }
            cout<<"Kiek namu darbu pazymiu kiekvienam studentui (1-20)? ";
            while(!(cin>>nd_sk)||nd_sk<1||nd_sk>20){
                cout<<"Skaicius neteisingai ivestas (galima ivesti tik nuo 1 iki 20). Prasau bandykite dar karta: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
            }
            if(kiekis==0){ //visi 5 failai iš eilės, su tuo paciu nd skaiciumi
                int dydziai[]={1000, 10000, 100000, 1000000, 10000000};
                for(int d:dydziai)
                    Generuoti_faila(d, nd_sk);
            }
            else
                Generuoti_faila(kiekis, nd_sk);
        }
        else if(meniu==6){
            int kiekis, rikiuoti;
            cout<<"Kuri faila padalinti? Iveskite 1000, 10000, 100000, 1000000, 10000000 arba 0, jei norite padalinti visus 5 failus: ";
            while(!(cin>>kiekis)||(kiekis!=0&&kiekis!=1000&&kiekis!=10000&&kiekis!=100000&&kiekis!=1000000&&kiekis!=10000000)){
                cout<<"Skaicius neteisingai ivestas (galima ivesti tik 0, 1000, 10000, 100000, 1000000 arba 10000000). Prasau bandykite dar karta: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
            }
            cout<<"Ar rikiuoti studentus pagal vardus (1), pavardes (2), nerikiuoti (3), galutini bala (4)? ";
            while(!(cin>>rikiuoti)||rikiuoti<1||rikiuoti>4){
                cout<<"Skaicius neteisingai ivestas (galima ivesti tik 1, 2, 3 arba 4). Prasau bandykite dar karta: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
            }
            if(kiekis==0){ //visi 5 failai iš eilės, kiekvienas padalinamas atskirai (gaunasi 10 failų)
                int dydziai[]={1000, 10000, 100000, 1000000, 10000000};
                for(int d:dydziai)
                    Dalinti_faila(d, rikiuoti);
            }
            else
                Dalinti_faila(kiekis, rikiuoti);
        }
        else
            break;
    }
    if(Grupe.empty()){
        cout<<"Nebuvo ivesta nei vieno studento."<<endl;
        return 0;
    }
    string spr; //pasirinkimas: vidurki, mediana arba abu
    cout<<"Ka man isvesti: galutini vidurki/mediana/abu? ";
    cin>>spr;
    while(spr!="vidurki"&&spr!="mediana"&&spr!="abu"){
        cout<<"Duomuo neteisingai ivestas (galima pasirinkti tik: vidurki, mediana arba abu). Prasau bandykite dar karta: ";
        cin>>spr;
    }
    int rikiuoti;
    cout<<"Ar man rikiuoti studentus pagal vardus (1), pavardes (2), nerikiuoti (3), galutini bala (4)? ";
    while(!(cin>>rikiuoti)||rikiuoti<1||rikiuoti>4){
        cout<<"Skaicius neteisingai ivestas (galima ivesti tik 1, 2, 3 arba 4). Prasau bandykite dar karta: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }
    if(rikiuoti==1)
        sort(Grupe.begin(), Grupe.end(), Pagal_varda);
    else if(rikiuoti==2)
        sort(Grupe.begin(), Grupe.end(), Pagal_pavarde);
    else if(rikiuoti==4)
        sort(Grupe.begin(), Grupe.end(), Pagal_galutini);
    //3 reiškia nerikiuojam, todėl studentai lieka tokia tvarka, kokia buvo įvesti
    int kur; //ką daryti su gautais rezultatais
    cout<<"Ka daryti su gautais rezultatais? Parodyti ekrane (1), sukurti faila rezultatai.txt (2), abu (3): ";
    while(!(cin>>kur)||kur<1||kur>3){
        cout<<"Skaicius neteisingai ivestas (galima ivesti tik 1, 2 arba 3). Prasau bandykite dar karta: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }
    if(kur==1||kur==3){ //rodom ekrane
        if(spr=="vidurki"){
            cout<<setw(20)<<left<<"Vardas"<<setw(20)<<left<<"Pavarde"<<setw(18)<<left<<"Galutinis (Vid.)"<<endl;
            for(int i=0; i<50; i++){
                cout<<"-";
            }
        }
        else if(spr=="mediana"){
            cout<<setw(20)<<left<<"Vardas"<<setw(20)<<left<<"Pavarde"<<setw(18)<<left<<"Galutinis (Med.)"<<endl;
            for(int i=0; i<50; i++){
                cout<<"-";
            }
        }
        else{ //abu
            cout<<setw(20)<<left<<"Vardas"<<setw(20)<<left<<"Pavarde"<<setw(18)<<left<<"Galutinis (Vid.)"<<setw(18)<<left<<"Galutinis (Med.)"<<endl;
            for(int i=0; i<68; i++){
                cout<<"-";
            }
        }
        cout<<endl;
        for(auto Past:Grupe){
            cout<<setw(20)<<left<<Past.vardas<<setw(20)<<left<<Past.pavarde;
            if(spr=="vidurki"||spr=="abu")
                cout<<setw(18)<<left<<fixed<<setprecision(2)<<Past.galutinis;
            if(spr=="mediana"||spr=="abu")
                cout<<setw(18)<<left<<fixed<<setprecision(2)<<Past.mediana;
            cout<<endl;
        }
    }
    if(kur==2||kur==3) //irasom i faila
        Rasyti_faila(Grupe, spr, "rezultatai.txt"); //tie patys rezultatai įrašomi ir į failą

    //v0.2: studentai padalinami į dvi grupes ir išvedami į du naujus failus.
    //Dalinama visada pagal galutinį balą su vidurkiu, todėl ir grupių failuose rodomas Galutinis (Vid.).
    //Prie failo vardo pridedamas studentų skaičius (pvz. vargsiukai10000.txt), kad kiekvieno failo rezultatai vienas kito neperrašytų.
    string kiekis=std::to_string(Grupe.size());
    vector <Studentas> vargsiukai, kietiakiai;
    Padalinti(Grupe, vargsiukai, kietiakiai);
    cout<<"Vargsiukai (<5.0): "<<vargsiukai.size()<<endl;
    cout<<"Kietiakiai (>=5.0): "<<kietiakiai.size()<<endl;

    Rasyti_faila(vargsiukai, "vidurki", "vargsiukai"+kiekis+".txt"); //galutinis < 5.0
    Rasyti_faila(kietiakiai, "vidurki", "kietiakiai"+kiekis+".txt"); //galutinis >= 5.0
    return 0;
}
