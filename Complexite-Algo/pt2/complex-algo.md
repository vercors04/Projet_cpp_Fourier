# Partie 2 - Question 3 : complexité algorithmique du produit

On note $p$ = `size()`, $q$ = `Q.size()` et $R = p+q-1$ (`Rsize`).

## Complexité algorithmique du produit naïf

```C++
Polynome Polynome::prodNaif(const Polynome& Q) const{
    int Psize=size(), Qsize=Q.size();
    if (Psize==0 || Qsize==0) {
        return Polynome(0);
    }
    int Rsize = Psize + Qsize - 1;
    Polynome R(Rsize);
    Polynome P2(*this);
    Polynome Q2(Q);
    P2.resize(Rsize,Complexe(0));
    Q2.resize(Rsize,Complexe(0));

    for (int k = 0; k < Rsize; k++) {
        R[k] = Complexe(0);
        for (int n = 0; n < k+1; n++) {
            R[k] += P2[n] * Q2[k-n];
        }
    }

    return R;
}
```

- `int Psize=size(), Qsize=Q.size();`, `if (...)` et `int Rsize = ...` -> $O(1)$
- `Polynome R(Rsize);` -> $O(R)$
- `Polynome P2(*this);` et `Polynome Q2(Q);` -> $O(p)+O(q)=O(R)$
- `P2.resize(...)` et `Q2.resize(...)` -> $O(R)$
- `for (int k = 0; k < Rsize; k++)` et `for (int n = 0; n < k+1; n++)` -> la boucle interne fait $k+1$ itérations à coût constant, soit $\sum_{k=0}^{R-1}(k+1)=\frac{R(R+1)}{2}$ itérations au total
- `return R;` -> $O(R)$

Soit $T(R)$ la fonction de coût du produit naïf et $a,b,c$ constantes, on obtient :
$$T(R) = a\frac{R(R+1)}{2} + bR + c = O(R^2)$$

Pour $p=q=n$, on a $R=2n-1$ donc $T(n)=O(n^2)$.

## Complexité algorithmique du produit par FFT

```C++
Polynome Polynome::operator*(const Polynome& Q) const{

    if (size()==0 || Q.size()==0) {
        return Polynome(0);
    }

    int Rsize = size()+Q.size()-1;

    int n = 1;
    while (n<Rsize){
        n*=2;
    }

    Polynome P2(*this);
    Polynome Q2(Q);
    P2.resize(n,Complexe(0));
    Q2.resize(n,Complexe(0));
    Polynome P3 = P2.FFT();
    Polynome Q3 = Q2.FFT();

    Polynome R(n);
    for (int i =0;i<n;i++){
        R[i]=P3[i]*Q3[i];
    }

    R = R.FFTinv();
    R.resize(Rsize);
    return R;
}
```

On note $m$ la valeur de `n` après la boucle `while` : c'est la plus petite puissance de 2 telle que $m \ge R$, donc $m < 2R$.

- `if (...)` et `int Rsize = ...` -> $O(1)$
- `while (n<Rsize) n*=2;` -> $\log_2(m)$ itérations, soit $O(\log m)$
- `Polynome P2(*this);`, `Polynome Q2(Q);` et les deux `resize(n,...)` -> $O(m)$
- `P2.FFT()` et `Q2.FFT()` -> $2 \times O(m\log m)$ car $m$ est une puissance de 2 (voir partie 1, question 4)
- `Polynome R(n);` et la boucle `R[i]=P3[i]*Q3[i];` -> $O(m)$
- `R.FFTinv();` -> deux boucles de conjugaison et une FFT, soit $O(m)+O(m\log m)$
- `R.resize(Rsize);` et `return R;` -> $O(m)$

Soit $T(m)$ la fonction de coût du produit par FFT, on obtient :
$$T(m) = 3\,O(m\log m) + O(m) = O(m\log m)$$

Pour $p=q=n$, on a $m < 2R < 4n$ donc $T(n) = O(n\log n)$.

`prod2PolyFFT` fait seulement `return P*Q;`, sa complexité est donc la même.
