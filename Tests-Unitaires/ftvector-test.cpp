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
    for (size_t i = 0; i < nul.size(); i++) {
        assert(res_nul[i] == Complexe(0) && resinv_nul[i] == Complexe(0));
    }

    // Vecteur de taille 1
    FTVector unique(1);
    unique[0]=Complexe(2,3);
    assert(unique.DFT() == unique && unique.DFTinv() == unique);

    // Vecteur de taille 2 (a,b) doit rendre (a+b,a-b)
    FTVector paire(2);
    paire[0]=Complexe(2,3);
    paire[1]=Complexe(4,5);
    const FTVector res = paire.DFT();
    assert(res.size() == 2);
    assert((res[0] - Complexe(6.0, 8.0)).norm() < 1e-12);
    assert((res[1] - Complexe(-2.0, -2.0)).norm() < 1e-12);

    // Vecteur (1,0,...,0) -> (1,1,...,1)
    FTVector uz(5); uz[0]=Complexe(1);
    uz = uz.DFT();
    for (size_t i = 0; i < uz.size(); i++) {
        assert((uz[i] - Complexe(1)).norm() < 1e-12);
    }
    // DFT inverse
    uz = uz.DFTinv();
    assert((uz[0] - Complexe(1)).norm() < 1e-12);
    for (size_t i = 1; i < uz.size(); i++) {
        assert((uz[i] - Complexe(0)).norm() < 1e-12);
    }

    // Vecteur simple (1,2,3,4) -> (10, -2+2i, -2, -2-2i)
    FTVector simple(4);
    simple[0]=Complexe(1); simple[2]=Complexe(3);
    simple[1]=Complexe(2); simple[3]=Complexe(4);
    simple = simple.DFT();
    assert((simple[0]-Complexe(10)).norm() < 1e-12 && (simple[1]-Complexe(-2,2)).norm() < 1e-12);
    assert((simple[2]-Complexe(-2)).norm() < 1e-12 && (simple[3]-Complexe(-2,-2)).norm() < 1e-12);
    // DFT inverse
    simple = simple.DFTinv();
    assert((simple[0]-Complexe(1)).norm() < 1e-12 && (simple[1]-Complexe(2)).norm() < 1e-12);
    assert((simple[2]-Complexe(3)).norm() < 1e-12 && (simple[3]-Complexe(4)).norm() < 1e-12);

    cout << "Tests fonctions DFT et DFTinv : OK" << endl;
}

void test_FFT(){
    // N=0
    const FTVector vide(0);
    FTVector res1_DFT = vide.DFT();
    FTVector res1_FFT = vide.FFT();
    assert(res1_DFT == vide && res1_FFT == vide);
    // Test FFT inverse
    assert(res1_FFT.FFTinv() == vide);

    // N=1
    FTVector unique(1); unique[0]=Complexe(2,3);
    const FTVector res2_DFT = unique.DFT(), res2_FFT = unique.FFT();
    assert(res2_DFT[0] == res2_FFT[0]);
    // Test FFT inverse
    const FTVector res2_inv = res2_FFT.FFTinv();
    assert(res2_inv[0] == unique[0]);

    // N=2
    FTVector paire(2); paire[0]=Complexe(2,3); paire[1]=Complexe(5,-9);
    const FTVector res3_DFT = paire.DFT(), res3_FFT = paire.FFT();
    assert((res3_DFT[0] - res3_FFT[0]).norm() < 1e-12);
    assert((res3_DFT[1] - res3_FFT[1]).norm() < 1e-12);
    // Test FFT inverse
    const FTVector res3_inv = res3_FFT.FFTinv();
    assert((res3_inv[0] - paire[0]).norm() < 1e-12);
    assert((res3_inv[1] - paire[1]).norm() < 1e-12);

    // N=3
    FTVector triplet(3); triplet[0]=Complexe(2,3); triplet[1]=Complexe(5,-9); triplet[2]=Complexe(50,-1);
    const FTVector res4_DFT = triplet.DFT(), res4_FFT = triplet.FFT();
    assert((res4_DFT[0] - res4_FFT[0]).norm() < 1e-12);
    assert((res4_DFT[1] - res4_FFT[1]).norm() < 1e-12);
    assert((res4_DFT[2] - res4_FFT[2]).norm() < 1e-12);
    // Test FFT inverse
    const FTVector res4_inv = res4_FFT.FFTinv();
    assert((res4_inv[0] - triplet[0]).norm() < 1e-12);
    assert((res4_inv[1] - triplet[1]).norm() < 1e-12);
    assert((res4_inv[2] - triplet[2]).norm() < 1e-12);

    // N=64
    FTVector qcq(64);
    for (size_t i = 0; i < qcq.size(); i++) {
        // i est de type size_t on doit cast en double
        qcq[i] = Complexe(static_cast<double>(i), -24.0 + static_cast<double>(i));
    }
    const FTVector res5_DFT = qcq.DFT(), res5_FFT = qcq.FFT();
    const FTVector res5_inv = res5_FFT.FFTinv();
    assert(res5_DFT.size() == qcq.size() && res5_FFT.size() == qcq.size());
    for (size_t i = 0; i < qcq.size(); i++) {
        // On diminue la precision car il est normal que l'erreur augmente legerement
        assert((res5_DFT[i] - res5_FFT[i]).norm() < 1e-11); 
        // Test FFT inverse
        assert((res5_inv[i] - qcq[i]).norm() < 1e-11); 
    }

    cout << "Tests fonctions DFT et DFTinv : OK" << endl;

}

int main () {

    test_constructeurs();
    test_DFT();
    test_FFT();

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
