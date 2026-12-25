#include "../complexe.h"

#include <cmath>

using std::cos;
using std::sin;
using std::exp;

const double PI = 4*std::atan(1);

// 2PI-periodique
Complexe f1(double x){
    return Complexe(cos(x));
}

double f1ex(double x){
    return cos(x);
}

// 2-periodique
Complexe f2(double x){
    double PI2 = PI*PI;
    return Complexe(PI2*sin(PI*x) + 9*PI2*cos(3*PI*x)/2);
}

double f2ex(double x){
    return sin(PI*x)+cos(3*PI*x)/2;
}

// 2PI-periodique
Complexe f3(double x){
    return Complexe((sin(x) - cos(x)*cos(x)) * exp(sin(x)));
}

double f3ex(double x){
    return exp(sin(x));
}
