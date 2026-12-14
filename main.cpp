//Kodas rašytas su Visual Studio Code programa.
//Lietuvių kalba naudojama tik komentarams, nes nenoriu, kad netyčia kodas užlūžtų.

//Kai testuoju ar kodas veikia:
//Kai per vs studio pasileidžiu terminalą darau g++ --version
//einu darau open ir select folder, kur kodas yra ir tada darau šitaip:
//g++ -std=c++17 -Wall Kodasv.cpp -o studentai.exe; .\studentai.exe

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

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
    };

Studentas Stud_iv(); //studento įvedimas

int main()
{
    vector <Studentas> Grupe;
    cout<<"Kiek yra studentu grupeje? ";
    int m;
    while(!(cin>>m)||m<0){
        cout<<"Duomuo neteisingai ivestas (galima ivesti tik sveikaji skaiciu, nemazesni uz 0). Bandykite dar karta. Kiek studentu grupeje? ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }
    for(auto z=0; z<m; z++)
        Grupe.push_back(Stud_iv());
    cout<<setw(12)<<left<<"Vardas"<<setw(20)<<left<<"Pavarde"<<setw(18)<<left<<"Galutinis (Vid.)"<<endl;
    for(int i=0; i<50; i++){
        cout<<"-";
    }
    cout<<endl;
    for(auto Past:Grupe){
        cout<<setw(12)<<left<<Past.vardas<<setw(20)<<left<<Past.pavarde<<setw(18)<<left<<fixed<<setprecision(2)<<Past.galutinis<<endl;
    }
    return 0;
}

Studentas Stud_iv(){
    int n, laikinas_paz, sum=0;
    Studentas Pirmas;
    cout<<"Iveskite studento duomenis: "<<endl;
    cout<<"Vardas: "; cin>>Pirmas.vardas;
    cout<<"Pavarde: "; cin>>Pirmas.pavarde;
    cout<<"Kiek pazymiu turi "<<Pirmas.vardas<<" "<<Pirmas.pavarde<<": ";
    while(!(cin>>n)||n<0){
        cout<<"Duomuo neteisingai ivestas (galima ivesti tik sveikaji skaiciu, nemazesni uz 0). Bandykite dar karta. Kiek studentu grupeje? "<<Pirmas.vardas<<" "<<Pirmas.pavarde<<": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    for(int a=0; a<n; a++){
        cout<<"Pazymys nr. "<<a+1<<": ";
        while(!(cin>>laikinas_paz)||laikinas_paz<1||laikinas_paz>10){
            cout<<"Duomuo neteisingai ivestas (galima ivesti tik sveikaji skaiciu nuo 1 iki 10). Pazymys nr. "<<a+1<<": ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        };
        Pirmas.paz.push_back(laikinas_paz);
        sum+=laikinas_paz;
    }
    cout<<"Iveskite "<<Pirmas.vardas<<" "<<Pirmas.pavarde<<" egzamino pazymi: ";
    while(!(cin>>Pirmas.egz)||Pirmas.egz<1||Pirmas.egz>10){
        cout<<"Duomuo neteisingai ivestas (galima ivesti tik sveikaji skaiciu nuo 1 iki 10). Iveskite egzamino pazymi: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    if(n!=0)
        Pirmas.galutinis=double(sum)/double(n)*0.4+Pirmas.egz*0.6;
    else
        Pirmas.galutinis=Pirmas.egz*0.6;
    return Pirmas;
}
