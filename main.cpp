#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace std;

// ============================================================================
// CLASA DE BAZA: Produs
// ============================================================================
class Produs {
protected:
    int id;
    string nume;
    double pretBaza;
    int stoc;
    static int totalProduseCreate; // Membru static (Cerinta 5)

public:
    // 1. Constructor implicit (Cerinta 3)
    Produs() : id(0), nume("Necunoscut"), pretBaza(1.0), stoc(0) {
        totalProduseCreate++;
    }
// 2. Constructor cu parametri folosind this-> (Cerinta 3)
    Produs(int id, const string& nume, double pretBaza, int stoc) {
        this->id = (id > 0) ? id : 1;
        this->nume = (!nume.empty()) ? nume : "Produs_Default";
        this->pretBaza = (pretBaza > 0) ? pretBaza : 1.0;
        this->stoc = (stoc >= 0) ? stoc : 0;
        totalProduseCreate++;
    }

    // 3. Constructor de copiere (Cerinta 3)
    Produs(const Produs& other) {
        this->id = other.id;
        this->nume = other.nume;
        this->pretBaza = other.pretBaza;
        this->stoc = other.stoc;
        totalProduseCreate++;
    }

    // 4. Destructor virtual cu mesaj (Cerinta 4)
    virtual ~Produs() {
        cout << "[Destructor Produs] Se elibereaza memoria pentru produsul: " << nume << " (ID: " << id << ")\n";
    }

    // Metoda statica (Cerinta 5)
    static int getTotalProduseCreate() {
        return totalProduseCreate;
    }

    // Getteri (Cerinta 2)
    int getId() const { return id; }
    string getNume() const { return nume; }
    double getPretBaza() const { return pretBaza; }
    int getStoc() const { return stoc; }

    // Setteri cu validare (Cerinta 2)
    bool setNume(const string& numeNou) {
        if (numeNou.empty()) {
            cout << "Eroare: Numele produsului nu poate fi gol!\n";
            return false;
        }
        this->nume = numeNou;
        return true;
    }

    bool setPretBaza(double pretNou) {
        if (pretNou <= 0) {
            cout << "Eroare: Pretul trebuie sa fie strict pozitiv (> 0)!\n";
            return false;
        }
        this->pretBaza = pretNou;
        return true;
    }

    bool setStoc(int stocNou) {
        if (stocNou < 0) {
            cout << "Eroare: Stocul nu poate fi negativ!\n";
            return false;
        }
        this->stoc = stocNou;
        return true;
    }

    // Metode supraincarcate (Cerinta 6)
    // Varianta 1: reducere procentuala (ex: 10%)
    void aplicaReducere(double procent) {
        if (procent > 0 && procent < 100) {
            pretBaza -= pretBaza * (procent / 100.0);
        } else {
            cout << "Procent invalid! Trebuie sa fie intre 1 si 99.\n";
        }
    }

    // Varianta 2: reducere cu suma fixa in RON (ex: -50 RON)
    void aplicaReducere(double sumaFixa, bool esteSumaFixa) {
        if (esteSumaFixa && sumaFixa > 0 && sumaFixa < pretBaza) {
            pretBaza -= sumaFixa;
        } else {
            cout << "Suma fixa invalida sau mai mare decat pretul produsului!\n";
        }
    }

    // Metode virtuale ce vor fi redefinite in clasele derivate (Cerinta 7)
    virtual double calculeazaPretFinal() const {
        return pretBaza * 1.19; // TVA standard 19%
    }

    virtual void afiseaza() const {
        cout << "ID: " << id << " | " << nume
             << " | Pret baza: " << fixed << setprecision(2) << pretBaza << " RON"
             << " | Stoc: " << stoc << " buc.";
    }

    virtual string getTip() const {
        return "Generic";
    }

    virtual string formateazaRaport() const {
        return "ID: " + to_string(id) + " | " + nume + " | Pret final: " + to_string(calculeazaPretFinal());
    }
};

int Produs::totalProduseCreate = 0;

// ============================================================================
// CLASA DERIVATA 1: ProdusAlimentar
// ============================================================================
class ProdusAlimentar : public Produs {
private:
    string dataExpirare;
    bool esteBio;

public:
    ProdusAlimentar() : Produs(), dataExpirare("2026-12-31"), esteBio(false) {}

    ProdusAlimentar(int id, const string& nume, double pretBaza, int stoc, const string& dataExp, bool bio)
        : Produs(id, nume, pretBaza, stoc) {
        this->dataExpirare = (!dataExp.empty()) ? dataExp : "2026-12-31";
        this->esteBio = bio;
    }

    ProdusAlimentar(const ProdusAlimentar& other) : Produs(other) {
        this->dataExpirare = other.dataExpirare;
        this->esteBio = other.esteBio;
    }

    ~ProdusAlimentar() override {
        cout << "[Destructor ProdusAlimentar] S-a sters alimentul: " << nume << "\n";
    }

    string getDataExpirare() const { return dataExpirare; }
    bool getEsteBio() const { return esteBio; }

    bool setDataExpirare(const string& dataNoua) {
        if (dataNoua.empty()) return false;
        dataExpirare = dataNoua;
        return true;
    }

    void setEsteBio(bool bio) { esteBio = bio; }

    // Redefinire calcul pret final: TVA redus 9% pentru alimente + taxa eco 5% daca e BIO (Cerinta 7)
    double calculeazaPretFinal() const override {
        double pretCuTVA = pretBaza * 1.09;
        return esteBio ? (pretCuTVA * 1.05) : pretCuTVA;
    }

    // Redefinire afisare (Cerinta 7)
    void afiseaza() const override {
        cout << "[ALIMENTAR] ";
        Produs::afiseaza();
        cout << " | Expira: " << dataExpirare
             << " | BIO: " << (esteBio ? "Da" : "Nu")
             << " | Pret Final (TVA 9%): " << fixed << setprecision(2) << calculeazaPretFinal() << " RON\n";
    }

    string getTip() const override { return "ALIMENTAR"; }

    string formateazaRaport() const override {
        return "[ALIMENTAR] ID: " + to_string(id) + " | " + nume +
               " | Stoc: " + to_string(stoc) +
               " | Expira: " + dataExpirare +
               " | BIO: " + string(esteBio ? "Da" : "Nu") +
               " | Pret final: " + to_string(calculeazaPretFinal()) + " RON";
    }
};

// ============================================================================
// CLASA DERIVATA 2: ProdusElectronic
// ============================================================================
class ProdusElectronic : public Produs {
private:
    int luniGarantie;
    double taxaTimbruVerde;

public:
    ProdusElectronic() : Produs(), luniGarantie(24), taxaTimbruVerde(15.0) {}

    ProdusElectronic(int id, const string& nume, double pretBaza, int stoc, int garantie, double timbruVerde)
        : Produs(id, nume, pretBaza, stoc) {
        this->luniGarantie = (garantie >= 0) ? garantie : 12;
        this->taxaTimbruVerde = (timbruVerde >= 0) ? timbruVerde : 0.0;
    }

    ProdusElectronic(const ProdusElectronic& other) : Produs(other) {
        this->luniGarantie = other.luniGarantie;
        this->taxaTimbruVerde = other.taxaTimbruVerde;
    }

    ~ProdusElectronic() override {
        cout << "[Destructor ProdusElectronic] S-a sters electronicul: " << nume << "\n";
    }

    int getLuniGarantie() const { return luniGarantie; }
    double getTaxaTimbruVerde() const { return taxaTimbruVerde; }

    bool setLuniGarantie(int luni) {
        if (luni < 0) {
            cout << "Eroare: Garantia nu poate fi negativa!\n";
            return false;
        }
        luniGarantie = luni;
        return true;
    }

    // Redefinire calcul pret final: TVA 19% + taxa timbru verde (Cerinta 7)
    double calculeazaPretFinal() const override {
        return (pretBaza * 1.19) + taxaTimbruVerde;
    }

    // Redefinire afisare (Cerinta 7)
    void afiseaza() const override {
        cout << "[ELECTRONIC] ";
        Produs::afiseaza();
        cout << " | Garantie: " << luniGarantie << " luni"
             << " | Timbru verde: " << taxaTimbruVerde << " RON"
             << " | Pret Final (TVA 19%): " << fixed << setprecision(2) << calculeazaPretFinal() << " RON\n";
    }

    string getTip() const override { return "ELECTRONIC"; }

    string formateazaRaport() const override {
        return "[ELECTRONIC] ID: " + to_string(id) + " | " + nume +
               " | Stoc: " + to_string(stoc) +
               " | Garantie: " + to_string(luniGarantie) + " luni" +
               " | Pret final: " + to_string(calculeazaPretFinal()) + " RON";
    }
};

// ============================================================================
// CLASA DE GESTIUNE: Magazin
// ============================================================================
class Magazin {
private:
    string numeMagazin;
    vector<Produs*> inventar; // Vector polimorfic de obiecte (Cerinta 1)

    int gasesteIndexDupaId(int id) const {
        for (size_t i = 0; i < inventar.size(); ++i) {
            if (inventar[i]->getId() == id) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

public:
    Magazin(const string& nume) : numeMagazin(nume) {}

    ~Magazin() {
        cout << "\n--- Inchidere magazin: eliberare memorie inventar ---\n";
        for (Produs* p : inventar) {
            delete p;
        }
        inventar.clear();
    }

    // Citire date initiale din fisierul date.in (Cerinta 8 & 10)
    void incarcaDinFisier(const string& numeFisier) {
        ifstream fin(numeFisier);
        if (!fin.is_open()) {
            cout << "ATENTIE: Fisierul '" << numeFisier << "' nu a fost gasit! Se porneste cu inventar gol.\n";
            return;
        }

        string tip;
        int incarcate = 0;
        while (fin >> tip) {
            int id, stoc;
            string nume;
            double pret;

            if (tip == "ALIMENTAR") {
                string dataExp;
                int bioInt;
                if (fin >> id >> nume >> pret >> stoc >> dataExp >> bioInt) {
                    if (pret > 0 && stoc >= 0 && gasesteIndexDupaId(id) == -1) {
                        inventar.push_back(new ProdusAlimentar(id, nume, pret, stoc, dataExp, bioInt == 1));
                        incarcate++;
                    }
                }
            } else if (tip == "ELECTRONIC") {
                int garantie;
                double timbru;
                if (fin >> id >> nume >> pret >> stoc >> garantie >> timbru) {
                    if (pret > 0 && stoc >= 0 && garantie >= 0 && gasesteIndexDupaId(id) == -1) {
                        inventar.push_back(new ProdusElectronic(id, nume, pret, stoc, garantie, timbru));
                        incarcate++;
                    }
                }
            }
        }
        fin.close();
        cout << "S-au incarcat cu succes " << incarcate << " produse din '" << numeFisier << "'.\n";
    }

    // 1. Afisare toate produsele
    void afiseazaToate() const {
        if (inventar.empty()) {
            cout << "Inventarul magazinului este gol.\n";
            return;
        }
        cout << "\n=== INVENTAR " << numeMagazin << " (" << inventar.size() << " produse) ===\n";
        for (const Produs* p : inventar) {
            p->afiseaza();
        }
    }

    // 2. Adaugare produs nou cu validari
    void adaugaProdus(Produs* p) {
        if (gasesteIndexDupaId(p->getId()) != -1) {
            cout << "Eroare: Exista deja un produs cu ID-ul " << p->getId() << "!\n";
            delete p;
            return;
        }
        inventar.push_back(p);
        cout << "Produs adaugat cu succes!\n";
    }

    // 3. Cautare supraincarcata (dupa ID sau dupa nume)
    void cautaProdus(int id) const {
        int idx = gasesteIndexDupaId(id);
        if (idx == -1) {
            cout << "Nu exista niciun produs cu ID-ul " << id << ".\n";
        } else {
            cout << "Produs gasit: ";
            inventar[idx]->afiseaza();
        }
    }

    void cautaProdus(const string& secventaNume) const {
        bool gasit = false;
        for (const Produs* p : inventar) {
            if (p->getNume().find(secventaNume) != string::npos) {
                p->afiseaza();
                gasit = true;
            }
        }
        if (!gasit) {
            cout << "Niciun produs nu contine '" << secventaNume << "' in nume.\n";
        }
    }

    // 4. Modificare pret si stoc
    void modificaProdus(int id, double pretNou, int stocNou) {
        int idx = gasesteIndexDupaId(id);
        if (idx == -1) {
            cout << "Produsul cu ID-ul " << id << " nu exista.\n";
            return;
        }
        bool okPret = inventar[idx]->setPretBaza(pretNou);
        bool okStoc = inventar[idx]->setStoc(stocNou);
        if (okPret && okStoc) {
            cout << "Produs actualizat cu succes!\n";
        }
    }

    // 5. Stergere produs
    void stergeProdus(int id) {
        int idx = gasesteIndexDupaId(id);
        if (idx == -1) {
            cout << "Nu se poate sterge: ID-ul " << id << " nu a fost gasit.\n";
            return;
        }
        delete inventar[idx];
        inventar.erase(inventar.begin() + idx);
        cout << "Produsul a fost eliminat din inventar.\n";
    }

    // 6. Aplicare reducere
    void aplicaReducereProdus(int id, int tipReducere, double valoare) {
        int idx = gasesteIndexDupaId(id);
        if (idx == -1) {
            cout << "Produs inexistent!\n";
            return;
        }
        if (tipReducere == 1) {
            inventar[idx]->aplicaReducere(valoare); // Apel metoda supraincarcata 1
        } else {
            inventar[idx]->aplicaReducere(valoare, true); // Apel metoda supraincarcata 2
        }
        cout << "Stare actualizata: ";
        inventar[idx]->afiseaza();
    }

    // 7. Statistici (Cerinta 9)
    void afiseazaStatistici() const {
        if (inventar.empty()) {
            cout << "Nu exista produse pentru a calcula statistici.\n";
            return;
        }
        double valoareTotalaStoc = 0.0;
        double sumaPreturiFinale = 0.0;
        const Produs* celMaiScump = inventar[0];

        for (const Produs* p : inventar) {
            double pf = p->calculeazaPretFinal();
            valoareTotalaStoc += pf * p->getStoc();
            sumaPreturiFinale += pf;
            if (pf > celMaiScump->calculeazaPretFinal()) {
                celMaiScump = p;
            }
        }

        cout << "\n=== STATISTICI MAGAZIN ===\n";
        cout << "Numar produse distincte in inventar: " << inventar.size() << "\n";
        cout << "Total obiecte Produs create in sesiune (static): " << Produs::getTotalProduseCreate() << "\n";
        cout << "Valoare totala inventar (cu TVA): " << fixed << setprecision(2) << valoareTotalaStoc << " RON\n";
        cout << "Pret mediu final per produs: " << (sumaPreturiFinale / inventar.size()) << " RON\n";
        cout << "Cel mai scump produs: " << celMaiScump->getNume()
             << " (" << celMaiScump->calculeazaPretFinal() << " RON)\n";
    }

    // 8. Salvare raport in raport.out (Cerinta 8)
    void salveazaRaport(const string& numeFisier) const {
        ofstream fout(numeFisier);
        if (!fout.is_open()) {
            cout << "Eroare la crearea fisierului " << numeFisier << "!\n";
            return;
        }
        fout << "====================================================\n";
        fout << "RAPORT INVENTAR - " << numeMagazin << "\n";
        fout << "====================================================\n";
        double total = 0;
        for (const Produs* p : inventar) {
            fout << p->formateazaRaport() << "\n";
            total += p->calculeazaPretFinal() * p->getStoc();
        }
        fout << "----------------------------------------------------\n";
        fout << "Valoare totala stoc: " << fixed << setprecision(2) << total << " RON\n";
        fout << "Total instante create (membru static): " << Produs::getTotalProduseCreate() << "\n";
        fout.close();
        cout << "Raportul a fost salvat cu succes in '" << numeFisier << "'.\n";
    }
};
// ============================================================================
// FUNCTII HELPER PENTRU VALIDAREA CITIRII DIN CONSOLA (Cerinta 10)
// ============================================================================
int citesteIntValid(const string& mesaj) {
    int val;
    while (true) {
        cout << mesaj;
        if (cin >> val) {
            return val;
        }
        cout << "Input invalid! Introduceti un numar intreg.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double citesteDoubleValid(const string& mesaj) {
    double val;
    while (true) {
        cout << mesaj;
        if (cin >> val) {
            return val;
        }
        cout << "Input invalid! Introduceti o valoare numerica.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// ============================================================================
// FUNCTIA MAIN (MENIU INTERACTIV)
// ============================================================================
int main() {
    Magazin magazin("TechFood Store");
    magazin.incarcaDinFisier("date.in");

    int optiune = -1;
    while (optiune != 0) {
        cout << "\n================ MENIU MAGAZIN ONLINE ================\n";
        cout << "1. Afiseaza toate produsele\n";
        cout << "2. Adauga produs nou (Alimentar / Electronic)\n";
        cout << "3. Cauta produs (dupa ID sau Nume)\n";
        cout << "4. Modifica pret si stoc produs\n";
        cout << "5. Sterge produs dupa ID\n";
        cout << "6. Aplica reducere unui produs (supraincarcare)\n";
        cout << "7. Afiseaza statistici magazin\n";
        cout << "8. Salveaza raport in 'raport.out'\n";
        cout << "0. Iesire\n";
        cout << "======================================================\n";

        optiune = citesteIntValid("Alegeti o optiune: ");

        switch (optiune) {
            case 1:
                magazin.afiseazaToate();
                break;

            case 2: {
                int tip = citesteIntValid("Tip produs (1 = Alimentar, 2 = Electronic): ");
                if (tip != 1 && tip != 2) {
                    cout << "Tip invalid! Alegeti 1 sau 2.\n";
                    break;
                }
                int id = citesteIntValid("ID produs (>0): ");
                if (id <= 0) { cout << "ID invalid!\n"; break; }

                string nume;
                cout << "Nume produs (fara spatii, ex: Laptop_Asus): ";
                cin >> nume;

                double pret = citesteDoubleValid("Pret baza (>0): ");
                int stoc = citesteIntValid("Stoc (>=0): ");
                if (pret <= 0 || stoc < 0) {
                    cout << "Date invalide! Pretul trebuie > 0 si stocul >= 0.\n";
                    break;
                }

                if (tip == 1) {
                    string dataExp;
                    cout << "Data expirare (YYYY-MM-DD): ";
                    cin >> dataExp;
                    int bio = citesteIntValid("Este BIO? (1 = Da, 0 = Nu): ");
                    magazin.adaugaProdus(new ProdusAlimentar(id, nume, pret, stoc, dataExp, bio == 1));
                } else {
                    int garantie = citesteIntValid("Luni garantie (>=0): ");
                    double timbru = citesteDoubleValid("Taxa timbru verde (>=0): ");
                    magazin.adaugaProdus(new ProdusElectronic(id, nume, pret, stoc, garantie, timbru));
                }
                break;
            }

            case 3: {
                int modCautare = citesteIntValid("Cautare dupa: 1 = ID, 2 = Nume: ");
                if (modCautare == 1) {
                    int id = citesteIntValid("Introduceti ID-ul: ");
                    magazin.cautaProdus(id);
                } else if (modCautare == 2) {
                    string nume;
                    cout << "Introduceti numele (sau o parte din nume): ";
                    cin >> nume;
                    magazin.cautaProdus(nume);
                } else {
                    cout << "Optiune de cautare invalida!\n";
                }
                break;
            }

            case 4: {
                int id = citesteIntValid("ID-ul produsului de modificat: ");
                double pretNou = citesteDoubleValid("Noul pret de baza: ");
                int stocNou = citesteIntValid("Noul stoc: ");
                magazin.modificaProdus(id, pretNou, stocNou);
                break;
            }

            case 5: {
                int id = citesteIntValid("ID-ul produsului de sters: ");
                magazin.stergeProdus(id);
                break;
            }

            case 6: {
                int id = citesteIntValid("ID-ul produsului: ");
                int tipRed = citesteIntValid("Tip reducere (1 = Procent %, 2 = Suma fixa RON): ");
                if (tipRed != 1 && tipRed != 2) {
                    cout << "Optiune invalida!\n";
                    break;
                }
                double val = citesteDoubleValid("Valoare reducere: ");
                magazin.aplicaReducereProdus(id, tipRed, val);
                break;
            }

            case 7:
                magazin.afiseazaStatistici();
                break;

            case 8:
                magazin.salveazaRaport("raport.out");
                break;

            case 0:
                cout << "La revedere!\n";
                break;

            default:
                cout << "Optiune inexistenta! Alegeti un numar intre 0 si 8.\n";
                break;
        }
    }

    return 0;
}

