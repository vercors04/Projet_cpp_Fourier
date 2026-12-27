#ifndef SPECTRAL_H
#define SPECTRAL_H

#include "../complexe.h"

#include <vector>

// On resout -u'' = f en dimension 1 et -Laplacien(u) = f en dimension 2, cas periodique
// f doit etre de moyenne nulle sinon une exeption est levee, et on renvoie u de moyenne nulle

std::vector<double> dim1(Complexe (*f)(double), int N, double L);

std::vector<std::vector<double>> dim2(Complexe (*f)(double,double), int Nx, int Ny, double Lx, double Ly);

#endif
