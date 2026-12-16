//Duomenų tipas (struktūra) Studentas ir visiems failams bendri include/using.
#pragma once //failas įtraukiamas tik vieną kartą, net jei #include parašytas keliuose failuose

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
#include <cstdlib> //exit(), kai baigiasi įvestis

#include <list> //v0.3: antras konteineris palyginimui su vector
#include <iterator> //v1.0: make_move_iterator

using std::list;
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
