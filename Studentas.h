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
