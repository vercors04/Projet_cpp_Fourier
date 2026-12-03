#include <iostream>
#include "complexe.h"
#include "FTVector.h"
using namespace std;

int main() {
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

  FTVector u(4);
  u[0] = 1; u[1] = 2; u[2] = 3; u[3] = 4;

  FTVector U = u.DFT();
  cout << "DFT(1, 2, 3, 4) :" << endl;
  for (size_t k = 0; k < U.size(); k++) U[k].affiche();

  return 0;
}
