#include "failai.h"
#include "ivedimas.h" //Tikrinti_pabaiga
#include "skaiciavimai.h" //Rask_mediana, Pagal_varda, Pagal_pavarde, Pagal_galutini, Padalinti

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

    //Laikas matuojamas tik tada, kai failas tikrai kuriamas (jei failas jau yra, išeinam anksčiau ir nieko nematuojam).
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
    auto buferis=std::chrono::high_resolution_clock::now(); //kaip pernai: atskirai matuojam įrašymą į buferį ir į failą

    std::ofstream G(failo_vardas);
    if(!G){
        cout<<"Nepavyko sukurti failo "<<failo_vardas<<endl;
        return;
    }
    G<<B.str(); //visas buferis į failą vienu kartu
    G.close();

    auto pabaiga=std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> i_buferi=buferis-pradzia;  //pažymių generavimas ir surašymas į buferį
    std::chrono::duration<double> i_faila=pabaiga-buferis;   //buferio įrašymas į failą
    std::chrono::duration<double> trukme=pabaiga-pradzia;
    cout<<endl<<"Sukurtas failas "<<failo_vardas<<" ("<<kiekis<<" studentu)"<<endl;
    cout<<"Irasymas i buferi uztruko: "<<fixed<<setprecision(6)<<i_buferi.count()<<" s"<<endl;
    cout<<"Irasymas i faila uztruko: "<<i_faila.count()<<" s"<<endl;
    cout<<"Failo kurimas is viso uztruko: "<<trukme.count()<<" s"<<endl;
}

void Skaityti_faila(vector <Studentas> &Grupe){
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

//Vieno sugeneruoto failo testas (kaip pernai skaitymas_is_genruoto_failo + studentu_rusiavimas):
//nuskaitom, surikiuojam, padalinam ir išvedam į vargsiukai<kiekis>.txt ir kietiakiai<kiekis>.txt.
//Kiekvienas žingsnis matuojamas atskirai, laikai grąžinami struktūroje Laikai.
//Jei failo nėra, grąžinami nuliai (L.skaitymas==0).
Laikai Testuoti_faila(int kiekis, int rikiuoti){
    using namespace std::chrono;
    Laikai L;
    string failo_vardas="studentai"+std::to_string(kiekis)+".txt";
    string k=std::to_string(kiekis);
    vector <Studentas> Grupe, vargsiukai, kietiakiai;

    //1. duomenų nuskaitymas iš failo
    auto pradzia=high_resolution_clock::now();
    Skaityti_sugeneruota(failo_vardas, Grupe);
    double skaitymas=duration<double>(high_resolution_clock::now()-pradzia).count();
    if(Grupe.empty())
        return L; //failo nėra, todėl ir laikų nėra
    L.skaitymas=skaitymas;
    cout<<endl<<"Failo is "<<kiekis<<" irasu nuskaitymo laikas: "<<fixed<<setprecision(6)<<L.skaitymas<<" s"<<endl;
    cout<<"Duomenys nuskaityti is failo. Rastas studentu skaicius: "<<Grupe.size()<<endl;

    //2. rikiavimas pagal naudotojo pasirinktą parametrą (3 - nerikiuojam)
    pradzia=high_resolution_clock::now();
    if(rikiuoti==1)
        sort(Grupe.begin(), Grupe.end(), Pagal_varda);
    else if(rikiuoti==2)
        sort(Grupe.begin(), Grupe.end(), Pagal_pavarde);
    else if(rikiuoti==4)
        sort(Grupe.begin(), Grupe.end(), Pagal_galutini);
    L.rikiavimas=duration<double>(high_resolution_clock::now()-pradzia).count();
    cout<<kiekis<<" irasu rikiavimo laikas: "<<fixed<<setprecision(6)<<L.rikiavimas<<" s"<<endl;

    //3. studentų dalijimas į dvi grupes
    pradzia=high_resolution_clock::now();
    Padalinti(Grupe, vargsiukai, kietiakiai);
    L.dalijimas=duration<double>(high_resolution_clock::now()-pradzia).count();
    cout<<kiekis<<" irasu dalijimo i dvi grupes laikas: "<<fixed<<setprecision(6)<<L.dalijimas<<" s"<<endl;

    //4. vargsiukų išvedimas į failą
    pradzia=high_resolution_clock::now();
    Rasyti_faila(vargsiukai, "vidurki", "vargsiukai"+k+".txt");
    L.vargsiukai=duration<double>(high_resolution_clock::now()-pradzia).count();
    cout<<kiekis<<" irasu irasymo i vargsiuku faila laikas: "<<fixed<<setprecision(6)<<L.vargsiukai<<" s"<<endl;

    //5. kietiakių išvedimas į failą
    pradzia=high_resolution_clock::now();
    Rasyti_faila(kietiakiai, "vidurki", "kietiakiai"+k+".txt");
    L.kietiakiai=duration<double>(high_resolution_clock::now()-pradzia).count();
    cout<<kiekis<<" irasu irasymo i kietiaku faila laikas: "<<fixed<<setprecision(6)<<L.kietiakiai<<" s"<<endl;

    cout<<"Vargsiukai (<5.0): "<<vargsiukai.size()<<", kietiakiai (>=5.0): "<<kietiakiai.size()<<endl;
    cout<<kiekis<<" irasu testo laikas: "<<fixed<<setprecision(6)<<L.skaitymas+L.rikiavimas+L.dalijimas+L.vargsiukai+L.kietiakiai<<" s"<<endl;
    return L;
}
