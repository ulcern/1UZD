//Mediana, palyginimo funkcijos rikiavimui ir dalijimas į dvi grupes.
#pragma once
#include "Studentas.h"

float Rask_mediana(vector <int> paz);
bool Pagal_varda(const Studentas &a, const Studentas &b); //rikiavimui pagal vardą
bool Pagal_pavarde(const Studentas &a, const Studentas &b); //rikiavimui pagal pavardę
bool Pagal_galutini(const Studentas &a, const Studentas &b); //rikiavimui pagal galutinį balą
void Padalinti(const vector <Studentas> &Grupe, vector <Studentas> &vargsiukai, vector <Studentas> &kietiakiai); //studentai padalinami į dvi grupes pagal galutinį balą (vid.)
