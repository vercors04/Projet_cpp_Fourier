#ifndef SPECTRAL_H
#define SPECTRAL_H

#include "../complexe.h"

#include <vector>

std::vector<double> dim1(Complexe (*f)(double), int N, double L);

std::vector<std::vector<double>> dim2(Complexe (*f)(double,double), int Nx, int Ny, double Lx, double Ly);

#endif
