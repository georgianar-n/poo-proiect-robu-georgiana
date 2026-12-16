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
