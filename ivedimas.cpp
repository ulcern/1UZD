#include "ivedimas.h"
#include "skaiciavimai.h" //Rask_mediana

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
            Tikrinti_pabaiga();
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
        Tikrinti_pabaiga();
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

//Jei įvestis pasibaigė (EOF - pvz. Ctrl+Z/Ctrl+D arba duomenys paduoti iš failo ir jie baigėsi),
//cin.clear() nebepadeda ir while ciklas kartotųsi amžinai. Todėl tokiu atveju programa baigiama.
void Tikrinti_pabaiga(){
    if(cin.eof()){
        cout<<endl<<"Ivestis baigesi (EOF), programa baigiama."<<endl;
        std::exit(0);
    }
}
