#include <iostream>
#include "complexe.h"
#include "polynome.h"
#include "FTVector.h"
using namespace std;

int main() {
    // ==== test polynomes ===
    Polynome P(4);
    P[0] = 1; P[1] = 2; P[2] = 3; P[3] = 4;

    Polynome Q(4);
    Q[0] = 1; Q[1] = 2; Q[2] = 3; Q[3] = 4;

    Polynome R = P.prodNaif(Q);
    R.affiche();




    return 0;
}

