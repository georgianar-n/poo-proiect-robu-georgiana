# Documentarea utilizării Asistentului AI

## Cele mai importante 5 prompturi utilizate

1. **Prompt:** *"Creează structura ierarhiei de clase în C++ pentru un magazin online cu clasa de bază Produs și clasele derivate ProdusAlimentar și ProdusElectronic, respectând încapsularea și constructorii ceruți."*
   * **Ce am folosit:** Am preluat scheletul claselor, lista de inițializare pentru apelul constructorului clasei de bază din clasele derivate și validările din setteri.

2. **Prompt:** *"Cum pot implementa polimorfismul într-o clasă Magazin care stochează atât produse alimentare, cât și electronice într-un singur vector?"*
   * **Ce am folosit:** Am utilizat un `std::vector<Produs*>` și metode virtuale (`calculeazaPretFinal()`, `afiseaza()`) redefinite cu `override` în clasele derivate.

3. **Prompt:** *"Arată-mi cum să supraîncarc o metodă aplicaReducere în clasa Produs astfel încât să accepte fie un procent, fie o sumă fixă."*
   * **Ce am folosit:** Am implementat cele două variante ale metodei `aplicaReducere` (una cu un parametru `double` pentru procent, alta cu doi parametri `double` și `bool` pentru sumă fixă).

4. **Prompt:** *"Cum citesc obiecte de tipuri diferite dintr-un fișier date.in în C++ și cum tratez cazul în care fișierul lipsește?"*
   * **Ce am folosit:** Am folosit un cuvânt cheie la începutul fiecărei linii (`ALIMENTAR` sau `ELECTRONIC`) pentru a decide ce tip de obiect să aloc dinamic cu `new`, plus verificarea `if (!fin.is_open())`.

5. **Prompt:** *"Cum previn blocarea programului în buclă infinită atunci când utilizatorul introduce litere în loc de cifre la meniul din consolă?"*
   * **Ce am folosit:** Am creat funcțiile ajutătoare `citesteIntValid()` și `citesteDoubleValid()` care folosesc `cin.clear()` și `cin.ignore()` pentru a curăța buffer-ul de intrare.

## Greșeală observată la AI și corectată

* **Problema propusă inițial de AI:** În prima variantă generată de AI, clasa `Magazin` folosea `vector<Produs>` (stocare prin valoare, nu prin pointeri), iar destructorul clasei `Produs` nu era declarat `virtual`.
* **De ce era greșit și cum am corectat:** Stocarea prin valoare în `vector<Produs>` provoca fenomenul de *object slicing* (pierderea atributelor specifice claselor `ProdusAlimentar` și `ProdusElectronic` și apelarea mereu a metodei din clasa de bază). De asemenea, fără destructor `virtual` în clasa de bază, la apelul `delete` pe un pointer `Produs*` nu s-ar fi apelat destructorii claselor derivate. Am corectat modificând colecția în `vector<Produs*>` și adăugând cuvântul cheie `virtual` la destructorul clasei `Produs`.

## Ce am învățat lucrând cu asistentul AI

Am învățat că asistentul AI accelerează foarte mult scrierea codului repetitiv și structurarea meniului, dar este esențial să înțeleg conceptele fundamentale de POO (precum polimorfismul prin pointeri, destructorii virtuali și gestionarea memoriei) pentru a detecta și corecta erorile subtile de proiectare.
