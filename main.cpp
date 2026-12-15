//Kodas rašytas su Visual Studio Code programa.
//Lietuvių kalba naudojama tik komentarams, nes nenoriu, kad netyčia kodas užlūžtų.

//Kai testuoju ar kodas veikia:
//Kai per vs studio pasileidžiu terminalą darau g++ --version
//einu darau open ir select folder, kur kodas yra ir tada darau šitaip:
//g++ -std=c++17 -Wall Kodas5.cpp -o studentai.exe; .\studentai.exe

//Čia v0.2 paimu kodą iš v0.1 ir dirbu iš naujo su tuo ką turiu taigi, Kodas12.cpp tampa Kodas1.cpp, nes naujame folder dirbu su juo

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm> //įvedame šitą, kai pradedame su mediana dirbti, nes reikia sort iš eilės 
#include <limits>
#include <random>
#include <fstream>
#include <sstream> //istringstream eilutei skaidyti 
#include <chrono> //matuoju failų kūrimo laiką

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

//Vieno failo testo laikai (sekundėmis). Kaip pernai, tik vietoj 5 atskirų double kintamųjų - viena struktūra.
struct Laikai{
    double skaitymas=0;
    double rikiavimas=0;
    double dalijimas=0;
    double vargsiukai=0; //vargsiukų failo išvedimas
    double kietiakiai=0; //kietiakų failo išvedimas
    };

Studentas Stud_iv();
Studentas Stud_iv_atsitiktinai();
void Skaityti_faila(vector <Studentas> &Grupe); //studentai nuskaitomi iš failo ir pridedami į Grupe
float Rask_mediana(vector <int> paz);
bool Pagal_varda(const Studentas &a, const Studentas &b); //rikiavimui pagal vardą
bool Pagal_pavarde(const Studentas &a, const Studentas &b); //rikiavimui pagal pavardę
void Rasyti_faila(const vector <Studentas> &Grupe, string spr, string failo_vardas); //rezultatai įrašomi į nurodytą failą
void Generuoti_faila(int kiekis, int nd_sk); //sukuria studentai<kiekis>.txt su atsitiktiniais pažymiais
void Padalinti(const vector <Studentas> &Grupe, vector <Studentas> &vargsiukai, vector <Studentas> &kietiakiai); //studentai padalinami į dvi grupes pagal galutinį balą (vid.)
bool Pagal_galutini(const Studentas &a, const Studentas &b); //rikiavimui pagal galutinį balą
void Skaityti_sugeneruota(string failo_vardas, vector <Studentas> &Grupe); //nuskaito sugeneruotą failą (be klausimų)
Laikai Testuoti_faila(int kiekis, int rikiuoti); //vieno failo testas: skaitymas, rikiavimas, dalijimas, 2 failai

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
        cout<<"6 - automatinis testas: visi 5 sugeneruoti failai padalinami 3 kartus ir isvedami laiku vidurkiai"<<endl;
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
            //Kaip pernai: parametras klausiamas tik kartą, o tada visi 5 failai testuojami KARTAI kartų be jokių klausimų.
            int rikiuoti;
            cout<<"Pagal ka rikiuoti? Pagal varda (1), pavarde (2), galutini bala (3): ";
            while(!(cin>>rikiuoti)||rikiuoti<1||rikiuoti>3){
                cout<<"Skaicius neteisingai ivestas (galima ivesti tik 1, 2 arba 3). Prasau bandykite dar karta: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
            }
            const int KARTAI=3;
            int dydziai[]={1000, 10000, 100000, 1000000, 10000000};
            Laikai sumos[5]; //kiekvienam failui sudedami visų kartų laikai
            for(int k=0; k<KARTAI; k++){
                cout<<endl<<k+1<<" iteracija:"<<endl;
                for(int i=0; i<5; i++){
                    Laikai L=Testuoti_faila(dydziai[i], rikiuoti);
                    sumos[i].skaitymas+=L.skaitymas;
                    sumos[i].rikiavimas+=L.rikiavimas;
                    sumos[i].dalijimas+=L.dalijimas;
                    sumos[i].vargsiukai+=L.vargsiukai;
                    sumos[i].kietiakiai+=L.kietiakiai;
                }
            }
            cout<<endl<<"VIDURKIAI IS "<<KARTAI<<" ITERACIJU (s):"<<endl;
            cout<<setw(12)<<left<<"Irasu"<<setw(12)<<left<<"Skaitymas"<<setw(12)<<left<<"Rikiavimas"<<setw(12)<<left<<"Dalijimas"
                <<setw(14)<<left<<"Vargsiukai"<<setw(14)<<left<<"Kietiakiai"<<"Is viso"<<endl;
            for(int i=0; i<5; i++){
                Laikai &S=sumos[i];
                double viso=S.skaitymas+S.rikiavimas+S.dalijimas+S.vargsiukai+S.kietiakiai;
                cout<<fixed<<setprecision(6)<<setw(12)<<left<<dydziai[i]<<setw(12)<<left<<S.skaitymas/KARTAI<<setw(12)<<left<<S.rikiavimas/KARTAI
                    <<setw(12)<<left<<S.dalijimas/KARTAI<<setw(14)<<left<<S.vargsiukai/KARTAI<<setw(14)<<left<<S.kietiakiai/KARTAI<<viso/KARTAI<<endl;
            }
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
    cout<<"Ar man rikiuoti studentus pagal vardus (1), pavardes (2), nerikiuoti (3)? ";
    while(!(cin>>rikiuoti)||rikiuoti<1||rikiuoti>3){
        cout<<"Skaicius neteisingai ivestas (galima ivesti tik 1, 2 arba 3). Prasau bandykite dar karta: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }
    if(rikiuoti==1)
        sort(Grupe.begin(), Grupe.end(), Pagal_varda);
    else if(rikiuoti==2)
        sort(Grupe.begin(), Grupe.end(), Pagal_pavarde);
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

    auto pradzia=std::chrono::high_resolution_clock::now();
    Rasyti_faila(vargsiukai, "vidurki", "vargsiukai"+kiekis+".txt"); //galutinis < 5.0
    Rasyti_faila(kietiakiai, "vidurki", "kietiakiai"+kiekis+".txt"); //galutinis >= 5.0
    std::chrono::duration<double> trukme=std::chrono::high_resolution_clock::now()-pradzia;
    cout<<"Grupiu isvedimas i du failus uztruko "<<fixed<<setprecision(3)<<trukme.count()<<" s"<<endl;
    return 0;
}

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
    //mt19937: atsitiktiniu skaiciu generatorius, random_device: duoda jam atsitiktine pradžią (seed).
    //static: generatorius sukuriamas tik 1 kartą (pirmo iškvietimo metu), veliau tik tesiamas.
    //Be static kiekvienam studentui butu kuriamas naujas generatorius ir pazymiai galetu kartotis.
    static std::mt19937 gen(std::random_device{}());

    //uniform_int_distribution:kiekvienas skaicius is intervalo gaunamas su vienoda tikimybe:
    //kiek: kiek paz sugeneruoti (nuo 0 iki 20), pazymys=vienas pazymys (nuo 1 iki 10).
    std::uniform_int_distribution<int> kiek(0, 20), pazymys(1, 10);

    int n, laikinas_paz, sum=0;
    float mediana;
    Studentas Pirmas;
    cout<<"Iveskite studento duomenis: "<<endl;
    cout<<"Vardas: "; cin>>Pirmas.vardas;
    cout<<"Pavarde: "; cin>>Pirmas.pavarde;

    //Atsitiktinis paz sk, todėl n gali buti ir 0.
    n=kiek(gen);
    cout<<"Sugeneruoti pazymiai:";

    for(int a=0; a<n; a++){
        laikinas_paz=pazymys(gen);
        Pirmas.paz.push_back(laikinas_paz);
        sum+=laikinas_paz;
        cout<<" "<<laikinas_paz;
    }

    //egz paž generuojamas nuo 1-10
    Pirmas.egz=pazymys(gen);
    cout<<endl<<"Egzamino rezultatas: "<<Pirmas.egz<<endl;

    //Gal bus daromas taip pat kaip Stud_iv funkcijoje.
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

void Skaityti_faila(vector <Studentas> &Grupe){
    string failo_vardas;
    std::ifstream F;
    //Jei failo nėra randam dar kartą arba grįžtam į meniu.
    while(true){
        cout<<"Iveskite failo varda (pvz.: kursiokai.txt studentai100000.txt, studentai10000.txt, studentai1000000.txt): ";
        cin>>failo_vardas;
        F.open(failo_vardas);
        if(F)
            break;
        F.clear();
        int toliau;
        cout<<"Failo '"<<failo_vardas<<"' ,deja, nepavyko atidaryti. Bandyti dar karta (1) ar grizti i meniu (2)? ";
        while(!(cin>>toliau)||(toliau!=1&&toliau!=2)){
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
        int n=Pirmas.paz.size(), sum=0;
        for(int p:Pirmas.paz)
            sum+=p;
        if(n!=0){
            Pirmas.galutinis=double(sum)/double(n)*0.4+Pirmas.egz*0.6;
            Pirmas.mediana=Rask_mediana(Pirmas.paz)*0.4+Pirmas.egz*0.6;
        }
        else{
            Pirmas.galutinis=Pirmas.egz*0.6;
            Pirmas.mediana=Pirmas.egz*0.6;
        }
        Grupe.push_back(Pirmas);
        nuskaityta++;
    }
    F.close();
    cout<<"Is failo nuskaityta studentu: "<<nuskaityta<<endl;
}

//Rezultatai įkeliami į nurodytą failą (tokia pat lentelė kaip ekrane).
//Ta pati funkcija naudojama rezultatai.txt, vargsiukai<kiekis>.txt ir kietiakiai<kiekis>.txt failams.
void Rasyti_faila(const vector <Studentas> &Grupe, string spr, string failo_vardas){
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

//Sugeneruojame studentų failą txt sistemoje
//pirma eilute antraste, toliau VardasX PavardeX, nd_sk nd pažymiai ir egzaminas.
void Generuoti_faila(int kiekis, int nd_sk){
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> pazymys(1, 10);

    string failo_vardas="studentai"+std::to_string(kiekis)+".txt";

    //Jei failas jau egzistuoja jo iš naujo nekuriame.
    //Testavimui turi būti naudojami tie patys failai.
    std::ifstream Tikrinti(failo_vardas);
    if(Tikrinti){
        cout<<"Geros naujienos! Sis failas su pasirinktu duomenu kiekiu jau yra sugeneruotas kompiuteryje ("<<failo_vardas<<")."<<endl;
        return;
    }
    Tikrinti.close();

    auto pradzia=std::chrono::high_resolution_clock::now(); //laikas pradedamas skaiciuoti

    //Kaip pernai: pirma viskas surašoma į buferį (stringstream), o tada į failą įrašoma vienu kartu.
    std::stringstream B;
    //antraštė
    B<<setw(21)<<left<<"Vardas"<<setw(23)<<left<<"Pavarde";
    for(int i=1; i<=nd_sk; i++)
        B<<setw(10)<<left<<"ND"+std::to_string(i);
    B<<"Egz."<<'\n';
    //studentai
    for(int i=1; i<=kiekis; i++){
        B<<setw(21)<<left<<"Vardas"+std::to_string(i)<<setw(23)<<left<<"Pavarde"+std::to_string(i);
        for(int j=0; j<nd_sk; j++)
            B<<setw(10)<<left<<pazymys(gen);
        B<<pazymys(gen)<<'\n'; //paskutinis skaicius - egzaminas
    }

    std::ofstream G(failo_vardas);
    if(!G){
        cout<<"Nepavyko sukurti failo "<<failo_vardas<<endl;
        return;
    }
    G<<B.str(); //visas buferis į failą vienu kartu
    G.close();

    auto pabaiga=std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> trukme=pabaiga-pradzia;
    cout<<"Sukurtas failas "<<failo_vardas<<" ("<<kiekis<<" studentu) per "<<fixed<<setprecision(3)<<trukme.count()<<" s"<<endl;
}

//Studentai padalinami į dvi grupes: galutinis < 5.0 - vargsiukai, galutinis >= 5.0 - kietiakiai.
//Lyginamas galutinis balas, skaičiuotas su vidurkiu (galutinis).
//Grupe perduodama per const &, todėl ji nekopijuojama ir nepakeičiama.
void Padalinti(const vector <Studentas> &Grupe, vector <Studentas> &vargsiukai, vector <Studentas> &kietiakiai){
    auto pradzia=std::chrono::high_resolution_clock::now();

    for(const auto &S:Grupe){
        if(S.galutinis<5.0)
            vargsiukai.push_back(S);
        else
            kietiakiai.push_back(S);
    }

    auto pabaiga=std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> trukme=pabaiga-pradzia;
    cout<<"Studentu dalijimas i dvi grupes uztruko "<<fixed<<setprecision(3)<<trukme.count()<<" s"<<endl;
}

//Rikiuojama didėjimo tvarka pagal galutinį balą (vidurkį).
bool Pagal_galutini(const Studentas &a, const Studentas &b){
    return a.galutinis<b.galutinis;
}

//Skaito sugeneruotą failą, kurio vardas jau žinomas (nereikia klausti naudotojo).
//Sugeneruotuose failuose visi pažymiai teisingi, todėl skaičius skaitom tiesiai į int (greičiau nei kiekvieną žodį tikrinti).
void Skaityti_sugeneruota(string failo_vardas, vector <Studentas> &Grupe){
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
        int n=Pirmas.paz.size(), sum=0;
        for(int p:Pirmas.paz)
            sum+=p;
        if(n!=0){
            Pirmas.galutinis=double(sum)/double(n)*0.4+Pirmas.egz*0.6;
            Pirmas.mediana=Rask_mediana(Pirmas.paz)*0.4+Pirmas.egz*0.6;
        }
        else{
            Pirmas.galutinis=Pirmas.egz*0.6;
            Pirmas.mediana=Pirmas.egz*0.6;
        }
        Grupe.push_back(Pirmas);
    }
    F.close();
}

//Vieno sugeneruoto failo testas (kaip pernai skaitymas_is_genruoto_failo + studentu_rusiavimas):
//nuskaitom, surikiuojam, padalinam ir išvedam į vargsiukai<kiekis>.txt ir kietiakiai<kiekis>.txt.
//Kiekvienas žingsnis matuojamas atskirai, laikai grąžinami struktūroje Laikai.
Laikai Testuoti_faila(int kiekis, int rikiuoti){
    using namespace std::chrono;
    Laikai L;
    string failo_vardas="studentai"+std::to_string(kiekis)+".txt";
    string k=std::to_string(kiekis);
    vector <Studentas> Grupe, vargsiukai, kietiakiai;

    auto pradzia=high_resolution_clock::now();
    Skaityti_sugeneruota(failo_vardas, Grupe);
    L.skaitymas=duration<double>(high_resolution_clock::now()-pradzia).count();
    if(Grupe.empty())
        return L;
    cout<<endl<<"Failo is "<<kiekis<<" irasu nuskaitymo laikas: "<<fixed<<setprecision(6)<<L.skaitymas<<" s"<<endl;

    pradzia=high_resolution_clock::now();
    if(rikiuoti==1)
        sort(Grupe.begin(), Grupe.end(), Pagal_varda);
    else if(rikiuoti==2)
        sort(Grupe.begin(), Grupe.end(), Pagal_pavarde);
    else
        sort(Grupe.begin(), Grupe.end(), Pagal_galutini);
    L.rikiavimas=duration<double>(high_resolution_clock::now()-pradzia).count();
    cout<<kiekis<<" irasu rikiavimo laikas: "<<fixed<<setprecision(6)<<L.rikiavimas<<" s"<<endl;

    pradzia=high_resolution_clock::now();
    Padalinti(Grupe, vargsiukai, kietiakiai);
    L.dalijimas=duration<double>(high_resolution_clock::now()-pradzia).count();

    pradzia=high_resolution_clock::now();
    Rasyti_faila(vargsiukai, "vidurki", "vargsiukai"+k+".txt");
    L.vargsiukai=duration<double>(high_resolution_clock::now()-pradzia).count();
    cout<<kiekis<<" irasu irasymo i vargsiuku faila laikas: "<<fixed<<setprecision(6)<<L.vargsiukai<<" s"<<endl;

    pradzia=high_resolution_clock::now();
    Rasyti_faila(kietiakiai, "vidurki", "kietiakiai"+k+".txt");
    L.kietiakiai=duration<double>(high_resolution_clock::now()-pradzia).count();
    cout<<kiekis<<" irasu irasymo i kietiaku faila laikas: "<<fixed<<setprecision(6)<<L.kietiakiai<<" s"<<endl;

    cout<<"Vargsiukai (<5.0): "<<vargsiukai.size()<<", kietiakiai (>=5.0): "<<kietiakiai.size()<<endl;
    cout<<kiekis<<" irasu testo laikas: "<<fixed<<setprecision(6)<<L.skaitymas+L.rikiavimas+L.dalijimas+L.vargsiukai+L.kietiakiai<<" s"<<endl;
    return L;
}
