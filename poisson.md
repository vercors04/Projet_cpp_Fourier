# Partie 3 - Résolution de l'équation de Poisson par FFT

## Problème

On cherche $u$ 1-périodique telle que :
$$-u''(x) = f(x), \quad x \in [0,1)$$
avec $f$ 1-périodique (pour l'instant, on verra ce qu'on peut faire quand
c'est pas le cas).

## Méthode

On écrit $u$ et $f$ en séries de Fourier :
$$u(x) = \sum_k \hat u(k)\, e^{2i\pi kx}, \qquad f(x)
= \sum_k \hat f(k)\, e^{2i\pi kx}$$

avec $\hat{u}(k) = \int_0^1 u(x)\, e^{-2i\pi k x}\, dx$ et
$\hat{f}(k) = \int_0^1 f(x)\, e^{-2i\pi k x}\, dx$.

Dérivée seconde :
$$\frac{d^2}{dx^2}\, e^{2i\pi kx} = -4\pi^2k^2\, e^{2i\pi kx}$$

Donc :
$$-u''(x) = \sum_k 4\pi^2k^2\, \hat u(k)\, e^{2i\pi kx}$$

En identifiant les coefficients de $-u''$ et de $f$,
on obtient pour chaque $k$ :

$$4\pi^2k^2\, \hat u(k) = \hat f(k)$$

Soit :
$$\hat u(k) = \frac{\hat f(k)}{4\pi^2k^2}, \quad k \neq 0$$

**Cas k=0 :**

Avec des conditions aux limites périodiques, l'équation de Poisson admet une
solution uniquement si $\hat{f}_{0}=0$. On peut donc choisir librement $\hat{u}_0$,
qui sera égal à la moyenne de la solution. Cela correspond au choix de la
constante d'intégration. ^[1: https://fr.wikipedia.org/wiki/M%C3%A9thodes_spectrales]

Detail : On intègre $-u''(x) = f(x)$ sur $[0, 1)$, la périodicité donne
$u'(1) = u'(0)$, donc :
$$\int_0^1 f(x)\,dx = 0 \iff \hat{f}(0) = 0$$

## Version discrète

On aurait $f$ aux points $x_j = j/N$, $j = 0, \dots, N-1$, avec $h = 1/N$.
On note $f_j = f(x_j)$ et on cherche $u_j \approx u(x_j)$.

On a : $\hat{f}(k) \approx \frac{1}{N} \sum_{j=0}^{N-1} f(x_j)\, e^{-2i\pi k \frac{j}{N}}
= \frac{1}{N} \sum_{j=0}^{N-1} f_j\, e^{-2i\pi k j / N}$

### Indices et fréquences

On calcule $F$, indicé de $0$ à $N-1$.
Les fréquences vont de $-N/2$ à $N/2-1$, donc la seconde moitié du tableau
correspond aux fréquences négatives. On pose
$$\tilde k = \begin{cases} k & \text{si } k < N/2 \\
k - N & \text{si } k \geq N/2 \end{cases}$$
donc
$$U_k = \frac{F_k}{4\pi^2 \tilde k^2}, \quad k \neq 0$$

### Comment tester le cas $k=0$

Par la définition de la DFT, on a :
$$F_k = \sum_{j=0}^{N-1} f_j \, e^{-2i\pi k j / N}$$

Pour $k=0$, on a :
$$F_0 = \sum_{j=0}^{N-1} f_j$$

La moyenne des $N$ valeurs vaut :
$$\bar{f} = \frac{1}{N}\sum_{j=0}^{N-1} f_j \iff \sum_{j=0}^{N-1} f_j = N\,\bar{f}
\iff F_0 = N\,\bar{f}$$

Ainsi : $F_0=0 \iff N\,\bar{f}=0 \iff \bar{f}=0$.

Cad, tester $F_0 \approx 0$ revient à tester que la moyenne discrète $\bar{f}$
est nulle.

Pour effectuer ce test dans notre algorithme, On pose
$$\Vert{}f\Vert{}_1 = \sum_{j=0}^{N-1} \vert{}f_j\vert{}
= N\,\overline{\vert{}f\vert{}}$$
où $\overline{\vert{}f\vert{}} = \frac{1}{N}\sum_{j=0}^{N-1} \vert{}f_j\vert{}$

Ainsi, tester $\vert F_{0}\vert \leq\varepsilon\cdot\Vert f\Vert_{1}$ revient à
tester que $\vert N\bar{f}\vert \leq\varepsilon\cdot(N\overline{\vert f\vert})
\iff\vert\bar{f}\vert \leq\varepsilon\cdot\overline{\vert f\vert}$.

### Algorithme

1. On construit le vecteur $(f_0, \dots, f_{N-1})$ à partir de la fonction $f$,
que l'on définit par $f_j = f(j/N)$ pour $j = 0, \dots, N-1$.
2. On vérifie que la condition en $k=0$ est respectée. Pour se faire, on
calcule :
$$S = \sum_{j=0}^{N-1} f_j,\qquad A = \sum_{j=0}^{N-1} \vert{}f_j\vert{}$$
et on vérifie si :
$\vert{}S\vert{} \leq \varepsilon \cdot A$, avec $\varepsilon = 10^{-10}$.

3. On calcule $F$ avec la transformée de fourrier $F=\operatorname{FFT}(f)$ de
$0$ à $N-1$.
4. Calculer $U_k = \dfrac{F_k}{4\pi^2 \tilde{k}^2}$
5. Calculer $\tilde{u}$ avec la FFT inverse : $\tilde{u} = \operatorname{FFTinv}(U)$
6. En théorie, $Im(\tilde{u})=0$. Pour vérifier que c'est vrai à une erreur
d'arrondi près, on calcule :
    - $r_{\text{im}} = \max_{0 \leq j \leq N-1} \vert{}\operatorname{Im}(\tilde{u}_j)\vert$.
    - L'échelle de la solution : $\Vert{}\tilde{u}\Vert{}_\infty = \max_{0 \leq j \leq N-1} \vert{}\tilde{u}_j\vert{}$.
    - Et on teste : $r_{\text{im}} \leq \varepsilon \cdot \Vert{}\tilde{u}\Vert{}_\infty$
7. Si le point 6 est valider : $u_j = \operatorname{Re}(\tilde{u}_j)$ pour $j = 0, \dots, N-1$.

## Comparaison avec les différences finies

## Validation
