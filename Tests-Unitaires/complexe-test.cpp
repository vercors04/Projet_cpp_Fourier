#include <iostream>
#include "../complexe.h"
#include "../FTVector.h"

using std::cout;
using std::endl;




    // ==== TEST CLASS COMPLEXE ==== //
int main() {

    // Tests d'initialisation
    Complexe nul; // Construction sans argument
    Complexe reel(1); // Construction avec un argument
    Complexe classique(1,2); // Construction avec deux arguments
    cout << "==== Tests d'initialisation ====" << endl;
    cout << "Construction sans argument : "; nul.affiche();
    cout << "Construction avec un argument : "; reel.affiche();
    cout << "Construction avec deux arguments : "; classique.affiche();

    // Tests de copie
    const Complexe constant(5,5);
    Complexe classique_copie(classique);
    Complexe constant_copie(constant);
    cout << "\n\n==== Tests de copie ====" << endl;
    cout << "Vecteur classique : "; classique.affiche();
    cout << "Vecteur classique (copie) : "; classique_copie.affiche();
    cout << "Vecteur constant : "; constant.affiche();
    cout << "Vecteur constant (copie) : "; constant_copie.affiche();
    
    classique_copie = reel; // On s'assure que les vecteurs et leur copie sont indépendants
    constant_copie = reel;
    cout << "\nApplication de l'opération *_copie = "; reel.affiche(); 
    cout << "Vecteur classique : "; classique.affiche();
    cout << "Vecteur classique (copie) : "; classique_copie.affiche();
    cout << "Vecteur constant : "; constant.affiche();
    cout << "Vecteur constant (copie) : "; constant_copie.affiche();

    // Tests de conversion implicite
    double x = 2.;
    classique_copie = classique_copie + 2;
    cout << "Test de la conversion implicite. On ajoute un type double à un "
         << "Complexe : "<< endl;
    cout << "On ajoute 2.0 à classique (copie) : ";
    classique_copie.affiche();

    Complexe a(1, 2), b(3, -1);
/*
    try {
        cout << "a = "; a.affiche();
        cout << "b = "; b.affiche();
        cout << "a + b = "; (a + b).affiche();
        cout << "a - b = "; (a - b).affiche();
        cout << "a * b = "; (a * b).affiche();
        cout << "a / b = "; (a / b).affiche();
        cout << "conj(a) = "; a.conjugate().affiche();
        cout << "|a| = " << a.norm() << endl;
        a / Complexe(0, 0);
    }catch (const exception& e) {
        cout << "erreur : " << e.what() << endl;
    }
*/  
return 0;
}
