# Pistes d'amélioration

## Autre manière de gérer le cas N pas puissance de 2 dans la FFT

A rechercher.

Au lieu de remplacer le calcul par la DFT quand N n'est pas une puissance de 2,
il existerait un algorithme :

Algorithme de Bluestein (Chirp-Z Transform) :
c'est la méthode universelle la plus simple à coder soi-même pour n'importe quel
$N$ (y compris premier). L'astuce consiste à réécrire l'exposant de la DFT :
$$nk = \frac{n^2 + k^2 - (k - n)^2}{2}$$
En substituant dans la somme de la DFT :
$$X_k = \omega^{k^2/2} \sum_{n=0}^{N-1} \left(x_n \omega^{n^2/2}\right) \omega^{-(k-n)^2/2}$$
On reconnaît une convolution linéaire entre la suite $x_n \omega^{n^2/2}$ et $\omega^{-m^2/2}$.
Tu peux donc la calculer exactement en utilisant une FFT radix-2 classique de
taille $M \ge 2N - 1$ (la puissance de 2 supérieure ou égale à $2N - 1$), avec
une complexité garantie en $O(N \log N)$
