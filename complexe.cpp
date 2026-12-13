#include <iostream>
#include <stdexcept>
#include <cmath>
#include "complexe.h"
using namespace std;

//----constructeurs----
Complexe::Complexe(double r, double i) : re(r), im(i) {}

Complexe::Complexe(const Complexe& C) : re(C.re), im(C.im) {}

Complexe::~Complexe() {}

//----fonctions----
double Complexe::norm() const {
  return sqrt(pow(re,2)+pow(im,2));
}

Complexe Complexe::conjugate() const {
  return Complexe(re, -im);
}



void Complexe::affiche() const {
  cout << re << (im < 0 ? " - " : " + ") << fabs(im) << "i" << endl;
}

//----operateurs----
Complexe Complexe::operator+(const Complexe& A) const {
  return Complexe(re + A.re, im + A.im);
}

Complexe Complexe::operator-(const Complexe& A) const {
  return Complexe(re - A.re, im - A.im);
}

Complexe Complexe::operator*(const Complexe& A) const {
  return Complexe(re * A.re - im * A.im,
                  re * A.im + im * A.re);
}

Complexe Complexe::operator/(const Complexe& A) const {
  if (A.re == 0 && A.im == 0) {
    throw std::overflow_error("Denominateur = 0");
  }
  double den = A.re * A.re + A.im * A.im;
  return Complexe((re * A.re + im * A.im) / den,
                  (im * A.re - re * A.im) / den);
}

Complexe& Complexe::operator=(const Complexe& A) {
  re = A.re;
  im = A.im;
  return *this;
}

Complexe& Complexe::operator+=(const Complexe& A) {
  re += A.re;
  im += A.im;
  return *this;
}

Complexe& Complexe::operator-=(const Complexe& A) {
  re -= A.re;
  im -= A.im;
  return *this;
}

Complexe& Complexe::operator*=(const Complexe& A) {
  *this = *this * A;
  return *this;
}

Complexe& Complexe::operator/=(const Complexe& A) {
  *this = *this / A;
  return *this;
}

bool Complexe::operator==(const Complexe& A)const{
  return (A.re==re && A.im==im);
}
    
bool Complexe::operator!=(const Complexe& A)const{
  return !(A.re==re && A.im==im);
}

//----fct externes----

Complexe expIm(double im){
  return Complexe (cos(im), sin(im));
}
