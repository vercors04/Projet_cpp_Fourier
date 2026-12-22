# Notes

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

### L'astuce algébrique : transformer un produit en convolution

On a la définition de la DFT :
$$U_k = \sum_{j=0}^{N-1} u_j e^{-\frac{2\pi i}{N} jk}, \qquad k = 0, \dots, N-1$$

Avec l'identité de Bluestein, on a :
$$(k - j)^2 = k^2 - 2jk + j^2 \implies jk = \frac{j^2 + k^2 - (k - j)^2}{2}$$

En substituant dans l'exponentielle :

$$-\frac{2\pi i}{N} jk = -\frac{\pi i}{N} j^2 - \frac{\pi i}{N} k^2 + \frac{\pi i}{N} (k - j)^2$$

En sortant les facteurs en $k^2$ de la somme, la DFT se réécrit :

$$U_k = \underbrace{e^{-\frac{\pi i}{N} k^2}}_{b_{k}^{*}} \sum_{j=0}^{N-1} \underbrace{\left( u_j \, e^{-\frac{\pi i}{N} j^2} \right)}_{a_j} \underbrace{e^{+\frac{\pi i}{N} (k - j)^2}}_{b_{k - j}}$$

Soit :
$$U_k = b_{k}^{*} \sum_{j=0}^{N-1} a_j b_{k - j}$$

Or, d'après Gasquet & Witomski (section 10.1.1), si $(\tilde{a}_j)_{j\in\mathbb{Z}}$
et $(\tilde{b}_j)_{j\in\mathbb{Z}}$ sont deux suites complexes périodiques de même
période $m$, leur convolution périodique est la suite complexe $(y_k)_{k\in\mathbb{Z}}$
de période $m$ définie par :
$$y_k = \sum_{j=0}^{m-1} \tilde{a}_j \,\tilde{b}_{k - j}, \qquad k \in \mathbb{Z}.$$

Le théorème 8.2.3 cité en section 10.1.1 (Gasquet & Witomski) donne, pour la
DFT $\mathscr{F}_m$ normalisée par $\frac{1}{m}$ :
$$\bigl(\mathscr{F}_m(y)\bigr)_n = m\,\bigl(\mathscr{F}_m(\tilde{a})\bigr)_n\,\bigl(\mathscr{F}_m(\tilde{b})\bigr)_n.$$

Comme nous plaçons le facteur $\frac{1}{m}$ sur $\mathcal{F}_m^{-1}$ et non sur
$\mathcal{F}_m$, on a $\mathscr{F}_m = \frac{1}{m}\mathcal{F}_m$.

On obtient donc :
$$\frac{1}{m}\bigl(\mathcal{F}_m(y)\bigr)_n =
m\left(\frac{1}{m}\bigl(\mathcal{F}_m(\tilde{a})\bigr)_n\right)\!
\left(\frac{1}{m}\bigl(\mathcal{F}_m(\tilde{b})\bigr)_n\right)
\implies \bigl(\mathcal{F}_m(y)\bigr)_n
= \bigl(\mathcal{F}_m(\tilde{a})\bigr)_n\,\bigl(\mathcal{F}_m(\tilde{b})\bigr)_n,$$

soit, en appliquant $\mathcal{F}_m^{-1}$ :
$$y = \mathcal{F}_m^{-1}\!\left(\mathcal{F}_m(\tilde{a}) \cdot \mathcal{F}_m(\tilde{b})\right),$$
où ($\cdot$) désigne le produit terme à terme.

On complète les vecteurs $(a_0, \dots, a_{N-1})$ et
$(b_0, \dots, b_{N-1}, b_{-(N-1)}, \dots, b_{-1})$ par des zéros pour obtenir
deux vecteurs de $m$ composantes ($m$ puissance de $2$, $m \ge 2N - 1$) :
$$\tilde{a} = (a_0, \dots, a_{N-1}, \underbrace{0, \dots, 0}_{m - N}),
\qquad \tilde{b} = (b_0, \dots, b_{N-1}, \underbrace{0, \dots,
0}_{m - 2N + 1}, b_{-(N-1)}, \dots, b_{-1}).$$

On prolonge les deux vecteurs obtenus en des suites de période $m$, et
l'expression de $U_k$ devient :
$$U_k = b_k^* \sum_{j=0}^{m-1} \tilde{a}_j \, \tilde{b}_{k - j}
= b_k^* \, y_k, \qquad k = 0, \dots, N - 1.$$

On obtient alors :
$$\boxed{U_k = b_k^* \sum_{j=0}^{N-1} a_j b_{k - j} = b_k^* \, y_k = b_k^*
\left(\mathcal{F}_{m}^{-1}\!\left(\mathcal{F}_{m}(\tilde{a})
\cdot \mathcal{F}_{m}(\tilde{b})\right)\right)_k,} \qquad k = 0, \dots, N - 1.$$
