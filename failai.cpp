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

    //Kaip pirma: pirma viskas surašoma į buferį (stringstream), o tada į failą įrašoma vienu kartu.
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

//Vieno sugeneruoto failo testas (kaiskaitymas_is_genruoto_failo + studentu_rusiavimas):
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
    Rikiuoti(Grupe, rikiuoti);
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
