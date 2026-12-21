#include "../polynome.h"
#include "../FTVector.h"
#include "../complexe.h"

#include <iostream>
#include <cassert>
#include <exception>

using std::cout;
using std::endl;
using std::exception;

void test_constructeurs(){
    // Taille par defaut
    const Polynome p1;
    assert(p1.size() == 0);
    // Tailles positives
    const Polynome p2(1), p3(5), p4(8);
    assert(p2.size() == 1 && p3.size() == 5 && p4.size() == 8);
    // Taille negative
    bool exception_levee = false;
    try {
        Polynome(-5);
    } catch (const exception&) {
        exception_levee = true;
    }
    assert(exception_levee);

    /*
    bool exception_levee = false;
    try {
        const Polynome(-5);
        (void)err; // Supprimer le warning du compilateur
    } catch (const exception&) {
        exception_levee = true;
    }
    assert(exception_levee);
    */

    // Par copie
    Polynome original(2);
    FTVector original_FT(2);
    original[0] = Complexe(1.0, 2.0); original_FT[0] = Complexe(1.0, 2.0);
    original[1] = Complexe(-3.0, 4.0); original_FT[1] = Complexe(-3.0, 4.0);

    // Construction par copie
    Polynome copie(original);
    Polynome copie_FT(original);
    assert(copie.size() == 2 && copie_FT.size() == 2);
    assert(copie[0] == original[0] && copie[1] == original[1]);
    assert(copie_FT[0] == original_FT[0] && copie_FT[1] == original_FT[1]);

    // Modification de la copie
    copie[0] = Complexe(9.0, 9.0); copie_FT[0] = Complexe(9.0, 9.0);
    copie.push_back(Complexe(5.0, -5.0));
    copie_FT.push_back(Complexe(5.0, -5.0));

    // La copie a change, l'original non
    assert(copie.size() == 3 && copie[0] == Complexe(9.0, 9.0));
    assert(copie_FT.size() == 3 && copie_FT[0] == Complexe(9.0, 9.0));
    assert(original.size() == 2 && original_FT.size() == 2);
    assert(original[0] == Complexe(1.0, 2.0) && original[1] == Complexe(-3.0, 4.0));
    assert(original_FT[0] == Complexe(1.0, 2.0) && original_FT[1] == Complexe(-3.0, 4.0));

    // Affectation par copie
    Polynome affect;
    FTVector affect_FT;
    affect = original; affect_FT = original_FT;
    affect[1] = Complexe(0.0, 0.0); affect_FT[1] = Complexe(0.0, 0.0);
    affect.push_back(Complexe(7.0, 0.0));
    affect_FT.push_back(Complexe(7.0, 0.0));
    assert(original.size() == 2 && original[1] == Complexe(-3.0, 4.0));
    assert(original_FT.size() == 2 && original_FT[1] == Complexe(-3.0, 4.0));

    cout << "Tests constructeurs Polynome : OK" << endl;
}

void test_prodNaif_simple(){
    // Polynome vide
    const Polynome p1, p2;
    const Polynome p3 = p1.prodNaif(p2);
    assert(p3.size() == 0);

    // Mult par polynome vide
    const Polynome nul(5);
    Polynome p4(5);
    p4[0]=Complexe(1); p4[1]=Complexe(2,1); p4[2]=Complexe(3,5); p4[3]=Complexe(4,8); p4[4]=Complexe(0,5);
    Polynome p5 = nul.prodNaif(p4);
    assert(p5.size() == 9);
    for (size_t i = 0; i < p5.size(); i++) assert(p5[i] == Complexe(0));

    // Test sur cas connus
    // (1 + 2x)(3 + x) = 3 + 7x + 2x^2  
    Polynome A(2), B(2);
    A[0]=Complexe(1); A[1]=Complexe(2);
    B[0]=Complexe(3); B[1]=Complexe(1);
    Polynome AB = A.prodNaif(B);
    assert(AB.size() == 3);
    assert(AB[0]==Complexe(3) && AB[1]==Complexe(7) && AB[2]==Complexe(2));


    // Coefficients complexes : (1 + ix)(1 - ix) = 1 + x^2
    Polynome C(2), D(2);
    C[0]=Complexe(1); C[1]=Complexe(0,1);
    D[0]=Complexe(1); D[1]=Complexe(0,-1);
    Polynome CD = C.prodNaif(D);
    assert(CD.size()==3 && CD[0]==Complexe(1) && CD[1]==Complexe(0) && CD[2]==Complexe(1));

    // Tailles differentes : (1 + x + x^2) * (2) = 2 + 2x + 2x^2
    Polynome E(3), F(1);
    E[0]=E[1]=E[2]=Complexe(1); F[0]=Complexe(2);
    Polynome EF = E.prodNaif(F);
    assert(EF.size()==3 && EF[0]==Complexe(2) && EF[1]==Complexe(2) && EF[2]==Complexe(2));

    cout << "Tests prodNaif() : OK" << endl;
}

void test_prodFFT_simple(){
    // (1 + 2x)(3 + x) = 3 + 7x + 2x^2
    Polynome A(2), B(2);
    A[0]=Complexe(1); A[1]=Complexe(2);
    B[0]=Complexe(3); B[1]=Complexe(1);
    Polynome AB(3);
    AB[0]=Complexe(3); AB[1]=Complexe(7); AB[2]=Complexe(2);
    assert(egal(A*B, AB));
    assert(egal(prod2PolyFFT(A,B), AB));

    // Coefficients complexes : (1 + ix)(1 - ix) = 1 + x^2
    Polynome C(2), D(2);
    C[0]=Complexe(1); C[1]=Complexe(0,1);
    D[0]=Complexe(1); D[1]=Complexe(0,-1);
    Polynome CD(3);
    CD[0]=Complexe(1); CD[1]=Complexe(0); CD[2]=Complexe(1);
    assert(egal(C*D, CD));

    // Tailles differentes : (1 + x + x^2) * (2) = 2 + 2x + 2x^2
    Polynome E(3), F(1);
    E[0]=E[1]=E[2]=Complexe(1); F[0]=Complexe(2);
    Polynome EF(3);
    EF[0]=EF[1]=EF[2]=Complexe(2);
    assert(egal(E*F, EF));

    // Taille 1 x 1 : (2+i)(3-i) = 7+i
    Polynome s(1), t(1);
    s[0]=Complexe(2,1); t[0]=Complexe(3,-1);
    Polynome st(1); st[0]=Complexe(7,1);
    assert(egal(s*t, st));

    // Polynomes vides
    const Polynome v1, v2;
    assert((v1*v2).size() == 0);

    cout << "Tests operator* et prod2PolyFFT : OK" << endl;
}

void testProdPol(FTVector V1, FTVector V2){
    Polynome P1(V1), P2(V2);
    Polynome P1P2n(P1.prodNaif(P2));
    Polynome P2P1n(P2.prodNaif(P1));
    Polynome P1P2(P1*P2);
    Polynome P2P1(P2*P1);
    Polynome P1P2p(prod2PolyFFT(P1,P2));
    Polynome P2P1p(prod2PolyFFT(P2,P1));
    // Taille attendue
    assert(P1P2n.size() == P1.size() + P2.size() - 1);
    // Commutativite
    assert(egal(P1P2n, P2P1n));
    // Les trois methodes donnent le meme resultat
    assert(egal(P1P2, P1P2n) && egal(P2P1, P2P1n));
    assert(egal(P1P2p, P1P2n) && egal(P2P1p, P2P1n));

    cout << "P1 * P2 (naif) :" << endl; P1P2n.affiche();
    cout << "P1 * P2 (FFT)  :" << endl; P1P2.affiche();
}


int main(){
   
    test_constructeurs();
    test_prodNaif_simple();
    test_prodFFT_simple();

    // tests main moodle
    FTVector V1(16), V2(16);
    for (int i = 0; i < 16; i++){
        V1[i] = Complexe(i % 5 - 2, 1);
        V2[i] = Complexe(3 - i % 4, i % 3);
    }
    testProdPol(V1, V2);

    FTVector V3(11), V4(11);
    for (int i = 0; i < 11; i++){
        V3[i] = Complexe(i - 5);
        V4[i] = Complexe(1, i % 2);
    }
    testProdPol(V3, V4);
}
