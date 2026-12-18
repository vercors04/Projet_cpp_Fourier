#include <iostream>
#include <cassert>
#include <cmath>
#include <exception>
#include "../complexe.h"
#include "../FTVector.h"

using std::cout;
using std::endl;
using std::abs;
using std::sqrt;
using std::exception;

void test_constructeurs(){
    // Constructeur par defaut
    const Complexe c1;
    assert(c1.real() == 0.0 && c1.imag() == 0.0);
    // Un seul argument positif
    const Complexe c2(5.0);
    assert(c2.real() == 5.0 && c2.imag() == 0.0);
    // Un seul argument negatif
    const Complexe c3(-3.5);
    assert(c3.real() == -3.5 && c3.imag() == 0.0);
    // Deux arguments positif et negatif
    const Complexe c4(3.0, -4.0);
    assert(c4.real() == 3.0 && c4.imag() == -4.0);
    // Deux arguments negatif et decimal
    const Complexe c5(-2.5, 7.25);
    assert(c5.real() == -2.5 && c5.imag() == 7.25);
    // Imaginaire pur
    const Complexe c6(0.0, 1.0);
    assert(c6.real() == 0.0 && c6.imag() == 1.0);
    // Copie d'un complexe
    Complexe c4b(c4);
    assert(c4b.real() == 3.0 && c4b.imag() == -4.0);
    // Modification de la copie ne change pas l'original
    c4b = c1;
    assert(c4b.real() == 0 && c4b.imag() == 0);
    assert(c4.real() == 3.0 && c4.imag() == -4.0);
    /* Pas de Conversion implicite.
    // Conversion implicite 
    Complexe c7(2.0,3.0);
    c7 + 5.0;
    assert(c7.real() == 7.0 && c7.imag() == 3.0);
    */
    cout << "Tests constructeurs Complexe : OK" << endl;
}

void test_comparaison(){
    // operator== et operator!=
    {
        // Zero et reflexivite
        const Complexe c0, c1(3.0,-4.0);
        assert(c0 == Complexe(0.0,0.0) && !(c0 != Complexe(0.0,0.0)));
        assert(c1 == c1 && !(c1 != c1));

        // Zeros signes
        const Complexe cz1(0.0,-0.0), cz2(-0.0,0.0);
        assert(cz1 == cz2 && !(cz1 != cz2));

        // Difference sur partie reelle seule
        const Complexe c2a(3.0,4.0), c2b(5.0,4.0);
        assert(!(c2a == c2b) && c2a != c2b);

        // Difference sur partie imaginaire seule
        const Complexe c3a(3.0,4.0), c3b(3.0,-4.0);
        assert(!(c3a == c3b) && c3a != c3b);

        // Difference sur les deux parties + symetrie
        const Complexe c4a(3.0,4.0), c4b(-1.0,2.0);
        assert(!(c4a == c4b) && c4a != c4b);
        assert(!(c4b == c4a) && c4b != c4a);
    }

    cout << "Tests comparaison Complexe : OK" << endl;
}

void test_fct_mb(){
    // Fonction norm()
    {
        // Nul
        const Complexe c1;
        assert(c1.norm() == 0.0);
        // Reel positif et negatif
        const Complexe c2a(5.0),c2b(-5.0);
        assert(c2a.norm() == 5.0 && c2b.norm() == 5.0);
        // Imaginaire pur positif et negatif
        const Complexe c3a(0.0,5.0),c3b(0.0,-5.0);
        assert(c3a.norm() == 5.0 && c3b.norm() == 5.0);
        // Complexe sur un cas exact
        const Complexe c4a(3.0,4.0), c4b(-3.0,-4.0);
        assert(c4a.norm() == 5.0 && c4b.norm() == 5.0);
        // Complexe diagonale unitee (1,1)
        const Complexe c5(1.0,1.0);
        assert(abs(c5.norm() - sqrt(2.0)) < 1e-12);
        // Complexe tres grand
        const Complexe c6(3.0e200,4.0e200);
        assert(abs(c6.norm() - 5.0e200) <= 1e-12 * 5.0e200);
        // Complexe tres petit
        const Complexe c7(3.0e-200,4.0e-200);
        assert(abs(c7.norm() - 5.0e-200) <= 1e-12 * 5.0e-200);
    }
    // Fonction conjugate
    {
        // Nul
        const Complexe c1;
        assert(c1.conjugate() == Complexe(0.0,0.0));
        // Reel 
        const Complexe c2(5.0);
        assert(c2.conjugate() == Complexe(5.0));
        // Complexe positif
        const Complexe c3(3.0,5.0);
        assert(c3.conjugate() == Complexe(3.0,-5.0));
        // Complexe negatif
        const Complexe c4(-3.0,-5.0);
        assert(c4.conjugate() == Complexe(-3.0,5.0));
        // Conjugate de Conjugate 
        const Complexe c5(3.0,-5.0);
        assert( (c5.conjugate()).conjugate() == c5);
    }
    cout << "Tests fonctions membres Complexe : OK" << endl;
}

void test_operators(){
    // operator+
    {
        // + par 0 dans les deux sens
        const Complexe c0, c1(3.0,-4.0);
        assert(c1+c0 == Complexe(3.0,-4.0) && c0+c1 == Complexe(3.0,-4.0));
        // Oposees et commutativite
        const Complexe c2a(3.0,-4.0), c2b(-3.0,4.0);
        assert(c2a+c2b == Complexe(0.0,0.0) && c2b+c2a == Complexe(0.0,0.0));
        // Quelconque et commutativite 
        const Complexe c3a(2.0,3.0), c3b(-5.0,4.0);
        assert(c3a+c3b == Complexe(-3.0,7.0) && c3b+c3a == Complexe(-3.0,7.0));
    }
    // operator-
    {
        // - par 0 dans les deux sens
        const Complexe c0, c1(3.0,-4.0);
        assert(c1-c0 == Complexe(3.0,-4.0) && c0-c1 == Complexe(-3.0,4.0));
        // Identiques
        const Complexe c2a(3.0,-4.0), c2b(3.0,-4.0);
        assert(c2a-c2b == Complexe(0.0,0.0) );
        // Quelconque
        const Complexe c3a(2.0,3.0), c3b(5.0,-4.0);
        assert(c3a-c3b == Complexe(-3.0,7.0));
        // Grands nombres proches
        const Complexe c4a(1e12+1.0,1e12),c4b(1e12,1e12);
        assert(c4a-c4b == Complexe(1.0,0.0));
    }
    // operator*
    {
        // Element nul
        const Complexe c0, c1(3.0,-4.0);
        assert(c0*c1 == Complexe(0.0,0.0) && c1*c0 == Complexe(0.0,0.0));
        // Element neutre
        const Complexe c2a(3.0,-4.0), c2b(1);
        assert(c2a*c2b == Complexe(3.0,-4.0) && c2b*c2a == Complexe(3.0,-4.0));
        // i^2 
        const Complexe c3(0.0,1.0);
        assert(c3*c3 == Complexe(-1.0));
        // (-i)^2 
        const Complexe c4(0.0,-1.0);
        assert(c4*c4 == Complexe(-1.0));
        // (-i)*i 
        const Complexe c5a(0.0,-1.0),c5b(0.0,1.0);
        assert(c5a*c5b == Complexe(1.0));
        // Quelconque + commutativite
        const Complexe c6a(2.0,-3.0), c6b(-4.0,5.0);
        assert(c6a*c6b == Complexe(7.0,22.0) && c6b*c6a == Complexe(7.0,22.0));
        // Distributivite
        const Complexe c7a(1.0,2.0), c7b(3.0,-1.0), c7c(-2.0,4.0);
        assert(c7a*(c7b+c7c) == Complexe(-5.0,5.0) && c7a*c7b+c7a*c7c == Complexe(-5.0,5.0)); 
    }
    // operator/
    {
        const Complexe c0, c1(3.0,-4.0);
        // Division par 1 et -1
        assert(c1 / Complexe(1.0,0.0) == Complexe(3.0,-4.0));
        assert(c1 / Complexe(-1.0,0.0) == Complexe(-3.0,4.0));
        // Division par i
        const Complexe c2(3.0,4.0);
        assert(c2 / Complexe(0.0,1.0) == Complexe(4.0,-3.0));

        // Division par soi-meme
        assert(c1 / c1 == Complexe(1.0,0.0));

        // Zero au numerateur
        assert(c0 / c1 == Complexe(0.0,0.0));

        // Division exacte
        assert(Complexe(7.0,22.0) / Complexe(2.0,-3.0) == Complexe(-4.0,5.0));

        // Division non entiere
        const Complexe d1 = Complexe(1.0,0.0) / Complexe(1.0,1.0);
        assert(abs(d1.real() - 0.5) < 1e-12 && abs(d1.imag() - (-0.5)) < 1e-12);

        // Aller-retour inverse
        const Complexe a(3.0,5.0), b(-2.0,7.0);
        const Complexe r = (a / b) * b;
        assert(abs(r.real() - a.real()) < 1e-12 && abs(r.imag() - a.imag()) < 1e-12);

        /* TODO : Pas stable numeriquement, voir si on modifie l'operateur
        
        // Stabilite numerique (tres grand)
        const Complexe g1(4.0e200,2.0e200), g2(2.0e200,0.0);
        const Complexe rg = g1 / g2;
        assert(abs(rg.real() - 2.0) < 1e-12 && abs(rg.imag() - 1.0) < 1e-12);

        // Stabilite numerique (tres petit)
        const Complexe p1(4.0e-200,2.0e-200), p2(2.0e-200,0.0);
        const Complexe rp = p1 / p2;
        assert(abs(rp.real() - 2.0) < 1e-12 && abs(rp.imag() - 1.0) < 1e-12);
        */
        
        // Division par zero
        bool exception_levee = false;
        try {
            const Complexe err = Complexe(3.0,4.0) / c0;
            (void)err; // Supprimer le warning du compilateur
        } catch (const exception&) {
            exception_levee = true;
        }
        assert(exception_levee);
        }

    cout << "Tests operateurs Complexe : OK" << endl;
}

    // ==== TEST CLASS COMPLEXE ==== //
int main() {

    test_constructeurs();
    test_comparaison();
    test_fct_mb();
    test_operators();

    return 0;
}
