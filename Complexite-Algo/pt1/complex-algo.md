# Partie 1 - Question 4 : complexité algorithmique

## Complexité algorithmique de la DFT

```C++
FTVector FTVector::DFT()const{
    int N = size();
    FTVector U(N);
    double piN2 = 2 * PI/N;

    for (int k = 0; k<N ; k++) {
        for (int j = 0; j<N; j++){
            U[k] += (*this)[j]*expIm(-k*j*piN2);
        }
    }
    return U;
}
```

On note `n=size()`.

- `int N = size();` -> 1
- `FTVector U(N);` -> $O(n)$
- `double piN2 = 2 * PI/N;` -> $O(1)$
- `for (int j = 0; j<N ; j++) {` -> 1 + (n+1) + n
- `for (int k = 0; k<N; k++){` -> n*(1 + (n+1) + n)
- `u[j] += (*this)[k]*expIm(j*k*piN2);` -> $O(n^2)$
- `u[j] *= Complexe(Ninv);` -> $O(n)$
- `return u;` -> 1

Soit $T(n)$ la fonction de coût de la DFT et $a,b,c$ constantes, on obtient :
$$ T(n) = an^2 + bn + c = O(n^2)$$

## Complexité algorithmique de la FFT

```C++
FTVector FTVector::FFT()const{
    int N = size();

    if (N <= 1) return *this;
    if (N & (N-1)) return DFT();

    double piM = PI*2/N;
    FTVector v_pair(N/2);
    FTVector v_impair(N/2);
    for (int j = 0; j<N/2 ; j++){
        v_pair[j] = (*this)[j] + (*this)[N/2 + j];
        v_impair[j] = expIm(-j*piM) * ((*this)[j]-(*this)[N/2 + j]);
    }

    v_pair=v_pair.FFT();
    v_impair=v_impair.FFT();

    FTVector U(N);
    for (int i = 0; i<N/2; i++){
        U[2*i] = v_pair[i];
        U[2*i + 1] = v_impair[i];
    }

    return U;
}
```

On s'intéresse seulement au cas N puissance de 2.
On note `n=size()`.

- `int N = size();` -> $O(1)$
- On ignore : `if (N <= 1) return *this;` et `if (N & (N-1)) return DFT();`
- `double piM = PI*2/N;` -> $O(1)$
- `FTVector v_pair(N/2);` -> $O(n/2)=O(n)$
- `FTVector v_impair(N/2);` -> $O(n/2)=O(n)$

```C++
   for (int j = 0; j<N/2 ; j++){
        v_pair[j] = (*this)[j] + (*this)[N/2 + j];
        v_impair[j] = expIm(-j*piM) * ((*this)[j]-(*this)[N/2 + j]);
    }
```

-> $n/2$ itérations d'un nombre constant d'opérations on a donc $O(n/2)=O(n)$

- `FTVector U(N);` -> O(n)

```C++
    for (int i = 0; i<N/2; i++){
        U[2*i] = v_pair[i];
        U[2*i + 1] = v_impair[i];
    }
```

-> $n/2$ itérations d'un nombre constant d'opérations on a donc $O(n/2)=O(n)$

- `return u` -> $O(1)$

### Appels récursifs

- `v_pair=v_pair.FFT();` -> O(n log n)
- `v_impair=v_impair.FFT();` -> O(n log n)

On note $T(n)$ le coût de la FFT pour un vecteur de taille $n$.

On a $T(n)=X(n)+Y(n)$. Où :

- $X(n)=2*T(n/2)$ qui correspond au coût de la partie récurcive de la fonction.
- $Y(n)=O(n)$ qui correspond au coût du reste de la fonction.

En développant 3 fois cette relation, on obtient successivement :
$$T(n)=2T\left(\frac{n}{2}\right)+cn = 4T\left(\frac{n}{4}\right)+2cn = 8T\left(\frac{n}{8}\right)+3cn$$

En développant $k$ fois, on a :
$$T(n)=2^{k}T\left(\frac{n}{2^{k}}\right)+kcn$$

L'appel récursif s'arrête lorsque $\frac{n}{2^{k}}=1 \iff k=log_{2}(n)$.

Ainsi : $$T(n)=nT(1)+cn\log_2(n) = O(nlog_{2}(n)) = O(nlog(n))$$