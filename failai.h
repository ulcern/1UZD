//Darbas su failais: generavimas, skaitymas, rašymas ir sugeneruotų failų dalijimas.
#pragma once
#include "Studentas.h"

void Generuoti_faila(int kiekis, int nd_sk); //sukuria studentai<kiekis>.txt su atsitiktiniais pažymiais
void Skaityti_faila(vector <Studentas> &Grupe); //studentai nuskaitomi iš failo ir pridedami į Grupe
void Skaityti_sugeneruota(string failo_vardas, vector <Studentas> &Grupe); //nuskaito sugeneruotą failą (be klausimų)
void Rasyti_faila(const vector <Studentas> &Grupe, string spr, string failo_vardas); //rezultatai įrašomi į nurodytą failą
Laikai Testuoti_faila(int kiekis, int rikiuoti); //vieno failo testas: skaitymas, rikiavimas, dalijimas, 2 failai (kiekvienas žingsnis matuojamas)
