#ifndef COMPLEXE_H
#define COMPLEXE_H

// Nombre complexe re + i*im
class Complexe {
  private:
    double re;
    double im;

  public:
    // constructeurs / destructeur
    explicit Complexe(double r = 0, double i = 0);
    Complexe(const Complexe&);
    ~Complexe();

    // fonctions
    double real ()const {return re;}
    double imag ()const {return im;}

    double norm() const;          
    Complexe conjugate() const;   
    void affiche() const;  

    // operateurs
    Complexe operator+(const Complexe&) const;
    Complexe operator-(const Complexe&) const;
    Complexe operator*(const Complexe&) const;
    Complexe operator/(const Complexe&) const;  
    Complexe& operator=(const Complexe&);
    Complexe& operator+=(const Complexe&);
    Complexe& operator-=(const Complexe&);
    Complexe& operator*=(const Complexe&);
    Complexe& operator/=(const Complexe&);
    bool operator==(const Complexe&)const;
    bool operator!=(const Complexe&)const;
};

#endif
