<pre>
Testavimo sistemos parametrai:
  Processor:	AMD Ryzen 5 5600H with Radeon Graphics (3.30 GHz)
  Installed RAM:	32.0 GB (27.9 GB usable)
  Storage:	477 GB
  System Type:	64-bit operating system, x64-based processor

1 Lentelė. Vector ir list efektyvumo tyrimas - vidutinis duomenų skaitymo iš failų greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.013099 s  |  0.040553 s  |  0.252904 s  |  2.516240 s  | 27.826799 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.003353 s  |  0.035082 s  |  0.245196 s  |  2.560692 s  | 26.945419 s  |
------------------------------------------------------------------------------------------------------------

2 Lentelė. Vector ir list efektyvumo tyrimas - vidutinis duomenų rikiavimo (pagal vardą) greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.000695 s  |  0.009359 s  |  0.090674 s  |  1.178361 s  | 14.863054 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.000188 s  |  0.002278 s  |  0.034227 s  |  0.403005 s  |  4.922990 s  |
------------------------------------------------------------------------------------------------------------

3 Lentelė. Vector ir list efektyvumo tyrimas - vidutinis duomenų dalijimo į dvi kategorijas greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.000376 s  |  0.003205 s  |  0.021812 s  |  0.217389 s  |  2.066683 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.000379 s  |  0.002606 s  |  0.036440 s  |  0.302802 s  |  3.014640 s  |
------------------------------------------------------------------------------------------------------------

4 Lentelė. Vector ir list efektyvumo tyrimas - vidutinis duomenų įrašymo į vargšiukų failą greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.022433 s  |  0.012704 s  |  0.091550 s  |  0.745936 s  |  6.779984 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.006461 s  |  0.015133 s  |  0.092134 s  |  0.720801 s  |  6.522865 s  |
------------------------------------------------------------------------------------------------------------

5 Lentelė. Vector ir list efektyvumo tyrimas - vidutinis duomenų įrašymo į kietiakų failą greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.013525 s  |  0.018293 s  |  0.125459 s  |  1.043340 s  |  9.337356 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.006414 s  |  0.037081 s  |  0.116031 s  |  0.960731 s  | 10.916781 s  |
------------------------------------------------------------------------------------------------------------

Išvada: didžiausias skirtumas tarp konteinerių pastebimas rikiuojant - list'ai (rikiuojant pagal vardą) rikiuojami apie 3 kartus greičiau
nei vektoriai (pvz. 10000000 eilučių: vector 14.86 s, list 4.92 s). Dalijimas į dvi grupes šiek tiek greitesnis su vektoriais
(10000000 eilučių: vector 2.07 s, list 3.01 s), o skaitymo ir įrašymo į failus laikai abiem konteineriams beveik vienodi.

//Bandymas (išvestis konsolėje):
PS C:\Users\Me\Documents\VU\5 Semestras\Objektinis programavimas\Kodas\1_uzduotis\v03\11. Pilna versija so I can test> g++ -std=c++17 -O2 -Wall main.cpp ivedimas.cpp skaiciavimai.cpp failai.cpp -o studentai.exe; .\studentai.exe
Kuri konteineri naudoti: vector (1) ar list (2)? 1
MENIU (vector, ivesta studentu: 0)
1 - ivesti studenta (pazymius rasyti ranka)
2 - ivesti studenta (pazymius sugeneruoti)
3 - nuskaityti studentus is failo
4 - baigti ir parodyti rezultatus
5 - sugeneruoti studentu faila
6 - padalinti sugeneruotus failus i vargsiukus ir kietiakius
7 - parodyti visu studentu adresus atmintyje
Pasirinkimas: 6
Kuri faila padalinti? Iveskite 1000, 10000, 100000, 1000000, 10000000 arba 0, jei norite padalinti visus 5 failus: 0
Ar rikiuoti studentus pagal vardus (1), pavardes (2), nerikiuoti (3), galutini bala (4)? 1
1 iteracija:
Failo is 1000 irasu nuskaitymo laikas: 0.030075 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 1000
1000 irasu rikiavimo laikas: 0.000635 s
1000 irasu dalijimo i dvi grupes laikas: 0.000351 s
Rezultatai irasyti i faila vargsiukai1000.txt
1000 irasu irasymo i vargsiuku faila laikas: 0.004697 s
Rezultatai irasyti i faila kietiakiai1000.txt
1000 irasu irasymo i kietiaku faila laikas: 0.004792 s
Vargsiukai (<5.0): 399, kietiakiai (>=5.0): 601
1000 irasu testo laikas: 0.040549 s
Failo is 10000 irasu nuskaitymo laikas: 0.042718 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 10000
10000 irasu rikiavimo laikas: 0.006678 s
10000 irasu dalijimo i dvi grupes laikas: 0.003888 s
Rezultatai irasyti i faila vargsiukai10000.txt
10000 irasu irasymo i vargsiuku faila laikas: 0.010724 s
Rezultatai irasyti i faila kietiakiai10000.txt
10000 irasu irasymo i kietiaku faila laikas: 0.023838 s
Vargsiukai (<5.0): 4195, kietiakiai (>=5.0): 5805
10000 irasu testo laikas: 0.087847 s
Failo is 100000 irasu nuskaitymo laikas: 0.249236 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 100000
100000 irasu rikiavimo laikas: 0.102808 s
100000 irasu dalijimo i dvi grupes laikas: 0.026969 s
Rezultatai irasyti i faila vargsiukai100000.txt
100000 irasu irasymo i vargsiuku faila laikas: 0.096166 s
Rezultatai irasyti i faila kietiakiai100000.txt
100000 irasu irasymo i kietiaku faila laikas: 0.143250 s
Vargsiukai (<5.0): 41243, kietiakiai (>=5.0): 58757
100000 irasu testo laikas: 0.618429 s
Failo is 1000000 irasu nuskaitymo laikas: 2.632085 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 1000000
1000000 irasu rikiavimo laikas: 1.153866 s
1000000 irasu dalijimo i dvi grupes laikas: 0.199356 s
Rezultatai irasyti i faila vargsiukai1000000.txt
1000000 irasu irasymo i vargsiuku faila laikas: 0.629639 s
Rezultatai irasyti i faila kietiakiai1000000.txt
1000000 irasu irasymo i kietiaku faila laikas: 0.904839 s
Vargsiukai (<5.0): 413599, kietiakiai (>=5.0): 586401
1000000 irasu testo laikas: 5.519784 s
Failo is 10000000 irasu nuskaitymo laikas: 27.054835 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 10000000
10000000 irasu rikiavimo laikas: 15.056218 s
10000000 irasu dalijimo i dvi grupes laikas: 2.492435 s
Rezultatai irasyti i faila vargsiukai10000000.txt
10000000 irasu irasymo i vargsiuku faila laikas: 8.232728 s
Rezultatai irasyti i faila kietiakiai10000000.txt
10000000 irasu irasymo i kietiaku faila laikas: 9.346686 s
Vargsiukai (<5.0): 4132732, kietiakiai (>=5.0): 5867268
10000000 irasu testo laikas: 62.182901 s
2 iteracija:
Failo is 1000 irasu nuskaitymo laikas: 0.005021 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 1000
1000 irasu rikiavimo laikas: 0.000776 s
1000 irasu dalijimo i dvi grupes laikas: 0.000414 s
Rezultatai irasyti i faila vargsiukai1000.txt
1000 irasu irasymo i vargsiuku faila laikas: 0.047182 s
Rezultatai irasyti i faila kietiakiai1000.txt
1000 irasu irasymo i kietiaku faila laikas: 0.019064 s
Vargsiukai (<5.0): 399, kietiakiai (>=5.0): 601
1000 irasu testo laikas: 0.072456 s
Failo is 10000 irasu nuskaitymo laikas: 0.034602 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 10000
10000 irasu rikiavimo laikas: 0.010834 s
10000 irasu dalijimo i dvi grupes laikas: 0.002911 s
Rezultatai irasyti i faila vargsiukai10000.txt
10000 irasu irasymo i vargsiuku faila laikas: 0.011528 s
Rezultatai irasyti i faila kietiakiai10000.txt
10000 irasu irasymo i kietiaku faila laikas: 0.014239 s
Vargsiukai (<5.0): 4195, kietiakiai (>=5.0): 5805
10000 irasu testo laikas: 0.074115 s
Failo is 100000 irasu nuskaitymo laikas: 0.237551 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 100000
100000 irasu rikiavimo laikas: 0.085280 s
100000 irasu dalijimo i dvi grupes laikas: 0.020129 s
Rezultatai irasyti i faila vargsiukai100000.txt
100000 irasu irasymo i vargsiuku faila laikas: 0.088106 s
Rezultatai irasyti i faila kietiakiai100000.txt
100000 irasu irasymo i kietiaku faila laikas: 0.103835 s
Vargsiukai (<5.0): 41243, kietiakiai (>=5.0): 58757
100000 irasu testo laikas: 0.534901 s
Failo is 1000000 irasu nuskaitymo laikas: 2.433429 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 1000000
1000000 irasu rikiavimo laikas: 1.178806 s
1000000 irasu dalijimo i dvi grupes laikas: 0.194716 s
Rezultatai irasyti i faila vargsiukai1000000.txt
1000000 irasu irasymo i vargsiuku faila laikas: 0.672709 s
Rezultatai irasyti i faila kietiakiai1000000.txt
1000000 irasu irasymo i kietiaku faila laikas: 0.917838 s
Vargsiukai (<5.0): 413599, kietiakiai (>=5.0): 586401
1000000 irasu testo laikas: 5.397498 s
Failo is 10000000 irasu nuskaitymo laikas: 29.444344 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 10000000
10000000 irasu rikiavimo laikas: 14.810080 s
10000000 irasu dalijimo i dvi grupes laikas: 1.830852 s
Rezultatai irasyti i faila vargsiukai10000000.txt
10000000 irasu irasymo i vargsiuku faila laikas: 6.106237 s
Rezultatai irasyti i faila kietiakiai10000000.txt
10000000 irasu irasymo i kietiaku faila laikas: 9.249919 s
Vargsiukai (<5.0): 4132732, kietiakiai (>=5.0): 5867268
10000000 irasu testo laikas: 61.441432 s
3 iteracija:
Failo is 1000 irasu nuskaitymo laikas: 0.004200 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 1000
1000 irasu rikiavimo laikas: 0.000675 s
1000 irasu dalijimo i dvi grupes laikas: 0.000364 s
Rezultatai irasyti i faila vargsiukai1000.txt
1000 irasu irasymo i vargsiuku faila laikas: 0.015420 s
Rezultatai irasyti i faila kietiakiai1000.txt
1000 irasu irasymo i kietiaku faila laikas: 0.016719 s
Vargsiukai (<5.0): 399, kietiakiai (>=5.0): 601
1000 irasu testo laikas: 0.037379 s
Failo is 10000 irasu nuskaitymo laikas: 0.044339 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 10000
10000 irasu rikiavimo laikas: 0.010566 s
10000 irasu dalijimo i dvi grupes laikas: 0.002816 s
Rezultatai irasyti i faila vargsiukai10000.txt
10000 irasu irasymo i vargsiuku faila laikas: 0.015858 s
Rezultatai irasyti i faila kietiakiai10000.txt
10000 irasu irasymo i kietiaku faila laikas: 0.016802 s
Vargsiukai (<5.0): 4195, kietiakiai (>=5.0): 5805
10000 irasu testo laikas: 0.090381 s
Failo is 100000 irasu nuskaitymo laikas: 0.271925 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 100000
100000 irasu rikiavimo laikas: 0.083933 s
100000 irasu dalijimo i dvi grupes laikas: 0.018339 s
Rezultatai irasyti i faila vargsiukai100000.txt
100000 irasu irasymo i vargsiuku faila laikas: 0.090379 s
Rezultatai irasyti i faila kietiakiai100000.txt
100000 irasu irasymo i kietiaku faila laikas: 0.129292 s
Vargsiukai (<5.0): 41243, kietiakiai (>=5.0): 58757
100000 irasu testo laikas: 0.593868 s
Failo is 1000000 irasu nuskaitymo laikas: 2.483206 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 1000000
1000000 irasu rikiavimo laikas: 1.202412 s
1000000 irasu dalijimo i dvi grupes laikas: 0.258095 s
Rezultatai irasyti i faila vargsiukai1000000.txt
1000000 irasu irasymo i vargsiuku faila laikas: 0.935459 s
Rezultatai irasyti i faila kietiakiai1000000.txt
1000000 irasu irasymo i kietiaku faila laikas: 1.307343 s
Vargsiukai (<5.0): 413599, kietiakiai (>=5.0): 586401
1000000 irasu testo laikas: 6.186515 s
Failo is 10000000 irasu nuskaitymo laikas: 26.981219 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 10000000
10000000 irasu rikiavimo laikas: 14.722865 s
10000000 irasu dalijimo i dvi grupes laikas: 1.876763 s
Rezultatai irasyti i faila vargsiukai10000000.txt
10000000 irasu irasymo i vargsiuku faila laikas: 6.000987 s
Rezultatai irasyti i faila kietiakiai10000000.txt
10000000 irasu irasymo i kietiaku faila laikas: 9.415463 s
Vargsiukai (<5.0): 4132732, kietiakiai (>=5.0): 5867268
10000000 irasu testo laikas: 58.997297 s
VIDURKIAI IS 3 ITERACIJU (s), konteineris: vector, rikiavimo pasirinkimas: 1
Irasu       Skaitymas   Rikiavimas  Dalijimas   Vargsiukai    Kietiakiai    Is viso
1000        0.013099    0.000695    0.000376    0.022433      0.013525      0.050128
10000       0.040553    0.009359    0.003205    0.012704      0.018293      0.084114
100000      0.252904    0.090674    0.021812    0.091550      0.125459      0.582399
1000000     2.516240    1.178361    0.217389    0.745936      1.043340      5.701265
10000000    27.826799   14.863054   2.066683    6.779984      9.337356      60.873877
Vidurkiai prideti i faila testavimo_rezultatai.txt
MENIU (vector, ivesta studentu: 0)
1 - ivesti studenta (pazymius rasyti ranka)
2 - ivesti studenta (pazymius sugeneruoti)
3 - nuskaityti studentus is failo
4 - baigti ir parodyti rezultatus
5 - sugeneruoti studentu faila
6 - padalinti sugeneruotus failus i vargsiukus ir kietiakius
7 - parodyti visu studentu adresus atmintyje
Pasirinkimas: 4
Nebuvo ivesta nei vieno studento.
Kuri konteineri naudoti: vector (1) ar list (2)? 2
MENIU (list, ivesta studentu: 0)
1 - ivesti studenta (pazymius rasyti ranka)
2 - ivesti studenta (pazymius sugeneruoti)
3 - nuskaityti studentus is failo
4 - baigti ir parodyti rezultatus
5 - sugeneruoti studentu faila
6 - padalinti sugeneruotus failus i vargsiukus ir kietiakius
7 - parodyti visu studentu adresus atmintyje
Pasirinkimas: 6
Kuri faila padalinti? Iveskite 1000, 10000, 100000, 1000000, 10000000 arba 0, jei norite padalinti visus 5 failus: 0
Ar rikiuoti studentus pagal vardus (1), pavardes (2), nerikiuoti (3), galutini bala (4)? 1
1 iteracija:
Failo is 1000 irasu nuskaitymo laikas: 0.003453 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 1000
1000 irasu rikiavimo laikas: 0.000256 s
1000 irasu dalijimo i dvi grupes laikas: 0.000508 s
Rezultatai irasyti i faila vargsiukai1000.txt
1000 irasu irasymo i vargsiuku faila laikas: 0.006579 s
Rezultatai irasyti i faila kietiakiai1000.txt
1000 irasu irasymo i kietiaku faila laikas: 0.004315 s
Vargsiukai (<5.0): 399, kietiakiai (>=5.0): 601
1000 irasu testo laikas: 0.015111 s
Failo is 10000 irasu nuskaitymo laikas: 0.035165 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 10000
10000 irasu rikiavimo laikas: 0.002316 s
10000 irasu dalijimo i dvi grupes laikas: 0.003088 s
Rezultatai irasyti i faila vargsiukai10000.txt
10000 irasu irasymo i vargsiuku faila laikas: 0.015651 s
Rezultatai irasyti i faila kietiakiai10000.txt
10000 irasu irasymo i kietiaku faila laikas: 0.063884 s
Vargsiukai (<5.0): 4195, kietiakiai (>=5.0): 5805
10000 irasu testo laikas: 0.120105 s
Failo is 100000 irasu nuskaitymo laikas: 0.262001 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 100000
100000 irasu rikiavimo laikas: 0.042402 s
100000 irasu dalijimo i dvi grupes laikas: 0.049540 s
Rezultatai irasyti i faila vargsiukai100000.txt
100000 irasu irasymo i vargsiuku faila laikas: 0.095282 s
Rezultatai irasyti i faila kietiakiai100000.txt
100000 irasu irasymo i kietiaku faila laikas: 0.129596 s
Vargsiukai (<5.0): 41243, kietiakiai (>=5.0): 58757
100000 irasu testo laikas: 0.578821 s
Failo is 1000000 irasu nuskaitymo laikas: 2.576798 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 1000000
1000000 irasu rikiavimo laikas: 0.388425 s
1000000 irasu dalijimo i dvi grupes laikas: 0.289481 s
Rezultatai irasyti i faila vargsiukai1000000.txt
1000000 irasu irasymo i vargsiuku faila laikas: 0.642603 s
Rezultatai irasyti i faila kietiakiai1000000.txt
1000000 irasu irasymo i kietiaku faila laikas: 0.919961 s
Vargsiukai (<5.0): 413599, kietiakiai (>=5.0): 586401
1000000 irasu testo laikas: 4.817269 s
Failo is 10000000 irasu nuskaitymo laikas: 24.552126 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 10000000
10000000 irasu rikiavimo laikas: 4.800109 s
10000000 irasu dalijimo i dvi grupes laikas: 2.920066 s
Rezultatai irasyti i faila vargsiukai10000000.txt
10000000 irasu irasymo i vargsiuku faila laikas: 6.512818 s
Rezultatai irasyti i faila kietiakiai10000000.txt
10000000 irasu irasymo i kietiaku faila laikas: 10.155454 s
Vargsiukai (<5.0): 4132732, kietiakiai (>=5.0): 5867268
10000000 irasu testo laikas: 48.940573 s
2 iteracija:
Failo is 1000 irasu nuskaitymo laikas: 0.003050 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 1000
1000 irasu rikiavimo laikas: 0.000176 s
1000 irasu dalijimo i dvi grupes laikas: 0.000272 s
Rezultatai irasyti i faila vargsiukai1000.txt
1000 irasu irasymo i vargsiuku faila laikas: 0.005072 s
Rezultatai irasyti i faila kietiakiai1000.txt
1000 irasu irasymo i kietiaku faila laikas: 0.010653 s
Vargsiukai (<5.0): 399, kietiakiai (>=5.0): 601
1000 irasu testo laikas: 0.019223 s
Failo is 10000 irasu nuskaitymo laikas: 0.035961 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 10000
10000 irasu rikiavimo laikas: 0.002090 s
10000 irasu dalijimo i dvi grupes laikas: 0.002369 s
Rezultatai irasyti i faila vargsiukai10000.txt
10000 irasu irasymo i vargsiuku faila laikas: 0.016474 s
Rezultatai irasyti i faila kietiakiai10000.txt
10000 irasu irasymo i kietiaku faila laikas: 0.033742 s
Vargsiukai (<5.0): 4195, kietiakiai (>=5.0): 5805
10000 irasu testo laikas: 0.090638 s
Failo is 100000 irasu nuskaitymo laikas: 0.240650 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 100000
100000 irasu rikiavimo laikas: 0.031278 s
100000 irasu dalijimo i dvi grupes laikas: 0.030735 s
Rezultatai irasyti i faila vargsiukai100000.txt
100000 irasu irasymo i vargsiuku faila laikas: 0.091269 s
Rezultatai irasyti i faila kietiakiai100000.txt
100000 irasu irasymo i kietiaku faila laikas: 0.111118 s
Vargsiukai (<5.0): 41243, kietiakiai (>=5.0): 58757
100000 irasu testo laikas: 0.505050 s
Failo is 1000000 irasu nuskaitymo laikas: 2.551318 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 1000000
1000000 irasu rikiavimo laikas: 0.417367 s
1000000 irasu dalijimo i dvi grupes laikas: 0.301790 s
Rezultatai irasyti i faila vargsiukai1000000.txt
1000000 irasu irasymo i vargsiuku faila laikas: 0.769814 s
Rezultatai irasyti i faila kietiakiai1000000.txt
1000000 irasu irasymo i kietiaku faila laikas: 0.967672 s
Vargsiukai (<5.0): 413599, kietiakiai (>=5.0): 586401
1000000 irasu testo laikas: 5.007960 s
Failo is 10000000 irasu nuskaitymo laikas: 24.929523 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 10000000
10000000 irasu rikiavimo laikas: 4.823176 s
10000000 irasu dalijimo i dvi grupes laikas: 2.925272 s
Rezultatai irasyti i faila vargsiukai10000000.txt
10000000 irasu irasymo i vargsiuku faila laikas: 6.308361 s
Rezultatai irasyti i faila kietiakiai10000000.txt
10000000 irasu irasymo i kietiaku faila laikas: 9.498229 s
Vargsiukai (<5.0): 4132732, kietiakiai (>=5.0): 5867268
10000000 irasu testo laikas: 48.484560 s
3 iteracija:
Failo is 1000 irasu nuskaitymo laikas: 0.003555 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 1000
1000 irasu rikiavimo laikas: 0.000132 s
1000 irasu dalijimo i dvi grupes laikas: 0.000357 s
Rezultatai irasyti i faila vargsiukai1000.txt
1000 irasu irasymo i vargsiuku faila laikas: 0.007733 s
Rezultatai irasyti i faila kietiakiai1000.txt
1000 irasu irasymo i kietiaku faila laikas: 0.004274 s
Vargsiukai (<5.0): 399, kietiakiai (>=5.0): 601
1000 irasu testo laikas: 0.016050 s
Failo is 10000 irasu nuskaitymo laikas: 0.034120 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 10000
10000 irasu rikiavimo laikas: 0.002428 s
10000 irasu dalijimo i dvi grupes laikas: 0.002360 s
Rezultatai irasyti i faila vargsiukai10000.txt
10000 irasu irasymo i vargsiuku faila laikas: 0.013274 s
Rezultatai irasyti i faila kietiakiai10000.txt
10000 irasu irasymo i kietiaku faila laikas: 0.013617 s
Vargsiukai (<5.0): 4195, kietiakiai (>=5.0): 5805
10000 irasu testo laikas: 0.065799 s
Failo is 100000 irasu nuskaitymo laikas: 0.232938 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 100000
100000 irasu rikiavimo laikas: 0.029002 s
100000 irasu dalijimo i dvi grupes laikas: 0.029045 s
Rezultatai irasyti i faila vargsiukai100000.txt
100000 irasu irasymo i vargsiuku faila laikas: 0.089852 s
Rezultatai irasyti i faila kietiakiai100000.txt
100000 irasu irasymo i kietiaku faila laikas: 0.107380 s
Vargsiukai (<5.0): 41243, kietiakiai (>=5.0): 58757
100000 irasu testo laikas: 0.488216 s
Failo is 1000000 irasu nuskaitymo laikas: 2.553961 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 1000000
1000000 irasu rikiavimo laikas: 0.403223 s
1000000 irasu dalijimo i dvi grupes laikas: 0.317136 s
Rezultatai irasyti i faila vargsiukai1000000.txt
1000000 irasu irasymo i vargsiuku faila laikas: 0.749986 s
Rezultatai irasyti i faila kietiakiai1000000.txt
1000000 irasu irasymo i kietiaku faila laikas: 0.994560 s
Vargsiukai (<5.0): 413599, kietiakiai (>=5.0): 586401
1000000 irasu testo laikas: 5.018866 s
Failo is 10000000 irasu nuskaitymo laikas: 31.354607 s
Duomenys nuskaityti is failo. Rastas studentu skaicius: 10000000
10000000 irasu rikiavimo laikas: 5.145683 s
10000000 irasu dalijimo i dvi grupes laikas: 3.198581 s
Rezultatai irasyti i faila vargsiukai10000000.txt
10000000 irasu irasymo i vargsiuku faila laikas: 6.747418 s
Rezultatai irasyti i faila kietiakiai10000000.txt
10000000 irasu irasymo i kietiaku faila laikas: 13.096659 s
Vargsiukai (<5.0): 4132732, kietiakiai (>=5.0): 5867268
10000000 irasu testo laikas: 59.542948 s
VIDURKIAI IS 3 ITERACIJU (s), konteineris: list, rikiavimo pasirinkimas: 1
Irasu       Skaitymas   Rikiavimas  Dalijimas   Vargsiukai    Kietiakiai    Is viso
1000        0.003353    0.000188    0.000379    0.006461      0.006414      0.016795
10000       0.035082    0.002278    0.002606    0.015133      0.037081      0.092181
100000      0.245196    0.034227    0.036440    0.092134      0.116031      0.524029
1000000     2.560692    0.403005    0.302802    0.720801      0.960731      4.948032
10000000    26.945419   4.922990    3.014640    6.522865      10.916781     52.322694
Vidurkiai prideti i faila testavimo_rezultatai.txt
MENIU (list, ivesta studentu: 0)
1 - ivesti studenta (pazymius rasyti ranka)
2 - ivesti studenta (pazymius sugeneruoti)
3 - nuskaityti studentus is failo
4 - baigti ir parodyti rezultatus
5 - sugeneruoti studentu faila
6 - padalinti sugeneruotus failus i vargsiukus ir kietiakius
7 - parodyti visu studentu adresus atmintyje
Pasirinkimas: 4
Nebuvo ivesta nei vieno studento.
</pre>
