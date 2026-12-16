# Proiect POO – Magazin Online (C++)

## Descrierea temei
Aplicația simulează sistemul de gestiune al unui magazin online (*TechFood Store*) care comercializează atât produse alimentare, cât și produse electronice. Programul permite încărcarea inventarului dintr-un fișier, vizualizarea, adăugarea, căutarea, modificarea și ștergerea produselor, aplicarea de reduceri, calculul statisticilor și exportul unui raport.

## Arhitectura claselor și relațiile dintre ele
* **`Produs` (Clasa de bază)**: Definește atributele comune (`id`, `nume`, `pretBaza`, `stoc`), contorul static `totalProduseCreate`, constructorii (implicit, cu parametri folosind `this->`, de copiere), destructorul virtual, metodele supraîncărcate `aplicaReducere()` și metodele virtuale `calculeazaPretFinal()` și `afiseaza()`.
* **`ProdusAlimentar` (Moștenește public `Produs`)**: Adaugă `dataExpirare` și `esteBio`. Redefinește `calculeazaPretFinal()` aplicând TVA de 9% și o taxă eco de 5% pentru produsele BIO.
* **`ProdusElectronic` (Moștenește public `Produs`)**: Adaugă `luniGarantie` și `taxaTimbruVerde`. Redefinește `calculeazaPretFinal()` aplicând TVA de 19% plus taxa de timbru verde.
* **`Magazin` (Relație de agregare/compoziție - conține `vector<Produs*>`)**: Gestionează colecția polimorfică de produse, operațiile CRUD, citirea din `date.in`, exportul în `raport.out` și eliberarea memoriei în destructor.

## Instrucțiuni de compilare și rulare
Compilare folosind `g++` (standard C++11 sau mai nou):
```bash
g++ -std=c++17 -Wall main.cpp -o magazin.exe
```

Rulare (asigurați-vă că `date.in` este în același director):
```bash
./magazin.exe
```

## Exemplu de rulare
```text
S-au incarcat cu succes 8 produse din 'date.in'.

================ MENIU MAGAZIN ONLINE ================
1. Afiseaza toate produsele
...
Alegeti o optiune: 1

=== INVENTAR TechFood Store (8 produse) ===
[ALIMENTAR] ID: 101 | Lapte_Bio_1L | Pret baza: 8.50 RON | Stoc: 40 buc. | Expira: 2026-12-25 | BIO: Da | Pret Final (TVA 9%): 9.73 RON
[ELECTRONIC] ID: 201 | Laptop_Lenovo_ThinkPad | Pret baza: 3200.00 RON | Stoc: 10 buc. | Garantie: 24 luni | Timbru verde: 25.00 RON | Pret Final (TVA 19%): 3833.00 RON
...
