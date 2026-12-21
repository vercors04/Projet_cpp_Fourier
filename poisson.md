# Partie 3 - Résolution de l'équation de Poisson par FFT

## Problème

On cherche $u$ 1-périodique telle que :
$$-u''(x) = f(x), \quad x \in [0,1)$$
avec $f$ 1-périodique (pour l'instant, on verra ce qu'on peut faire quand c'est pas le cas).

## methode

On écrit $u$ et $f$ en séries de Fourier :
$$u(x) = \sum_k \hat u(k)\, e^{2i\pi kx}, \qquad f(x) = \sum_k \hat f(k)\, e^{2i\pi kx}$$

dérivée seconde :
$$\frac{d^2}{dx^2}\, e^{2i\pi kx} = -4\pi^2k^2\, e^{2i\pi kx}$$

Donc :
$$-u''(x) = \sum_k 4\pi^2k^2\, \hat u(k)\, e^{2i\pi kx}$$

En identifiant les coefficients de $-u''$ et de $f$, on obtient pour chaque $k$ :
$$4\pi^2k^2\, \hat u(k) = \hat f(k)$$

Soit :
$$\hat u(k) = \frac{\hat f(k)}{4\pi^2k^2}, \quad k \neq 0$$

Il faudra gérer le cas k=0.


## Version discrète

On aurait $f$ aux points $x_j = j/N$, $j = 0, \dots, N-1$,

