#include <iostream>
#include "complexe.h"
#include "FTVector.h"
using namespace std;

int main() {

  // ==== TEST COMPLEXES ====
  Complexe a(1, 2), b(3, -1);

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
  } catch (const exception& e) {
    cout << "erreur : " << e.what() << endl;
  }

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



  return 0;
}
