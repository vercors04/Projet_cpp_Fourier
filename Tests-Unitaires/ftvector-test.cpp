#include <iostream>
#include <cassert>
#include <exception>

#include "../FTVector.h"
#include "../complexe.h"

using std::cout;
using std::endl;
using std::exception;

void test_constructeurs(){

    // Taille par defaut
    const FTVector u1;
    assert(u1.size() == 0);
    // Tailles positives
    const FTVector u2(1), u3(5), u4(8);
    assert(u2.size() == 1 && u3.size() == 5 && u4.size() == 8);
    // Taille negative
    bool exception_levee = false;
    try {
        const FTVector err(-5);
        (void)err; // Supprimer le warning du compilateur
    } catch (const exception&) {
        exception_levee = true;
    }
    assert(exception_levee);
    
    // Par copie
    FTVector original(2);
        original[0] = Complexe(1.0, 2.0);
        original[1] = Complexe(-3.0, 4.0);

        // Construction par copie (generee par le compilateur)
        FTVector copie(original);
        assert(copie.size() == 2);
        assert(copie[0] == original[0] && copie[1] == original[1]);

        // Modification de la copie
        copie[0] = Complexe(9.0, 9.0);
        copie.push_back(Complexe(5.0, -5.0));

        // La copie a change, l'original non
        assert(copie.size() == 3 && copie[0] == Complexe(9.0, 9.0));
        assert(original.size() == 2);
        assert(original[0] == Complexe(1.0, 2.0) && original[1] == Complexe(-3.0, 4.0));

        // Affectation par copie
        FTVector affect;
        affect = original;
        affect[1] = Complexe(0.0, 0.0);
        affect.push_back(Complexe(7.0, 0.0));
        assert(original.size() == 2 && original[1] == Complexe(-3.0, 4.0));

    cout << "Tests constructeurs FTVector : OK" << endl;
}

void test_DFT(){
    // Vecteur nul
    const FTVector nul(5);
    const FTVector res_nul = nul.DFT();
    const FTVector resinv_nul = nul.DFTinv();
    for (int i = 0; i < nul.size(); i++) {
        assert(res_nul[i] == Complexe(0) && resinv_nul[i] == Complexe(0));
    }

    // Vecteur de taille 1
    FTVector unique(1);
    unique[0]=Complexe(2,3);
    assert(unique.DFT() == unique && unique.DFTinv() == unique);

    // Vecteur de taille 2 (a,b) doit rendre (a+b,a-b)
    FTVector paire(2), res_paire(2);
    paire[0]=Complexe(2,3);
    paire[1]=Complexe(4,5);
    const FTVector res = paire.DFT();
    assert(res.size() == 2);
    assert((res[0] - Complexe(6.0, 8.0)).norm() < 1e-12);
    assert((res[1] - Complexe(-2.0, -2.0)).norm() < 1e-12);


    cout << "Tests fonctions DFT et DFTinv : OK" << endl;
}

int main (int argc, char *argv[]) {

    test_constructeurs();
    test_DFT();

    return 0;
}

/*
  // ==== TEST DFT ====

  FTVector u(4);
  u[0] = 1; u[1] = 2; u[2] = 3; u[3] = 4;

  FTVector U = u.DFT();
  cout << "DFT(1, 2, 3, 4) - attendu : (10, -2+2i, -2, -2-2i) :" << endl;
  U.affiche();

  u=U.DFTinv();
  cout << "DFTinv (10, -2+2i, -2, -2-2i) - attendu (1, 2, 3, 4)"<<endl;
  u.affiche();
  

  // ==== TEST FFT ====

  FTVector v(4);
  v[0] = 1; v[1] = 2; v[2] = 3; v[3] = 4;

  FTVector V = v.FFT();
  cout << "FFT(1, 2, 3, 4) - attendu : (10, -2+2i, -2, -2-2i) :" << endl;
  V.affiche();

  v = V.FFTinv();
  cout << "FFTinv (10, -2+2i, -2, -2-2i) - attendu (1, 2, 3, 4)" << endl;
  v.affiche();

*/
