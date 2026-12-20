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
        const Polynome err(-5);
        (void)err; // Supprimer le warning du compilateur
    } catch (const exception&) {
        exception_levee = true;
    }
    assert(exception_levee);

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
    assert((p5[0]-nul[0]).norm() < 1e-12 && (p5[1]-nul[1]).norm() < 1e-12 && (p5[2]-nul[2]).norm() < 1e-12);
    assert((p5[3]-nul[3]).norm() < 1e-12 && (p5[4]-nul[4]).norm() < 1e-12);


    cout << "Tests simples sur prodNaif() de Polynome : OK" << endl;
}

void testProdPol(FTVector V1, FTVector V2){
    Polynome P1(V1), P2(V2);
    Polynome P1P2n(P1.prodNaif(P2));
    Polynome P2P1n(P2.prodNaif(P1));
    Polynome P1P2(P1*P2);
    Polynome P2P1(P2*P1);
    Polynome P1P2p(prod2PolyFFT(P1,P2));
    Polynome P2P1p(prod2PolyFFT(P2,P1));
    //
    // Ajouter des appels de fonctions permettant la validation du resultat,
    // notamment des fonctions d'affichage des polynomes.
    //
}


int main(){
   
    test_constructeurs();
    test_prodNaif_simple();
    /*
    //--> construire deux vecteurs V1 et V2 de longueur 16
    //    selon vos outils de la classe FTVector.
    FTVector V1(...), V2(...);
    testProdPol(V1,V2);
    //
    //--> construire deux vecteurs V3 et V4 de longueur 11
    //    selon vos outils de la classe FTVector.
    FTVector V3(...), V4(...);
    testProdPol(V3,V4);
    //
    */
}
