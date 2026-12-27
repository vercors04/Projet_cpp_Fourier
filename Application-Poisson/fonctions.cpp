#include "../complexe.h"

#include <cmath>

using std::cos;
using std::sin;
using std::exp;

const double PI = 4*std::atan(1);
const double PI2 = PI*PI;

// 2PI-periodique
Complexe f1(double x){
    return Complexe(cos(x));
}

double f1ex(double x){
    return cos(x);
}

// 2-periodique
Complexe f2(double x){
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

// (1,1) periodique
Complexe f4(double x, double y){
    return Complexe(8*PI2*sin(2*PI*x)*cos(2*PI*y));
}

double f4ex(double x, double y){
    return sin(2*PI*x)*cos(2*PI*y);
}

// (2pi,pi) periodique
Complexe f5(double x, double y){
    return Complexe(5*cos(x)*sin(2*y)/2);
}

double f5ex(double x, double y){
    return cos(x)*sin(2*y)/2;
}

// (2pi,2pi) periodique
Complexe f6(double x, double y){
    return Complexe((sin(x)-cos(x)*cos(x)+cos(y)-sin(y)*sin(y))*exp(sin(x)+cos(y)));
}

double f6ex(double x, double y){
    return exp(sin(x)+cos(y));
}
