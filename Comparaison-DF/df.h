#ifndef DF_H
#define DF_H

#include "../complexe.h"

#include <vector>


std::vector<double> dim1DF(Complexe (*f)(double), int N, double L);

std::vector<std::vector<double>> dim2DF(Complexe (*f)(double,double), int N, double L);

#endif
