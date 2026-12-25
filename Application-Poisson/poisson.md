# Partie 3 - Résolution de l'équation de Poisson par FFT

## Problème

On cherche $u$ 1-périodique telle que :
$$-u''(x) = f(x), \quad x \in [0,1)$$
avec $f$ 1-périodique (pour l'instant, on verra ce qu'on peut faire quand
c'est pas le cas).

*Si on veut $f$ L-périodique, on résoud $-u''(x) = f(x)$ sur $[0, L)$.*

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
$$\tilde k = \begin{cases} k & \text{si } k < N/2 \quad(k≤⌊(N−1)/2⌋\text{ si N impair}) \\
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
4. Poser $U_0=0$ et pour $k=1,\dots,N-1$, calculer $U_k = \dfrac{F_k}{4\pi^2 \tilde{k}^2}$
5. Calculer $\tilde{u}$ avec la FFT inverse : $\tilde{u} = \operatorname{FFTinv}(U)$
6. En théorie, $Im(\tilde{u})=0$. Pour vérifier que c'est vrai à une erreur
d'arrondi près, on calcule :
    - $r_{\text{im}} = \max_{0 \leq j \leq N-1} \vert{}\operatorname{Im}(\tilde{u}_j)\vert$.
    - L'échelle de la solution : $\Vert{}\tilde{u}\Vert{}_\infty = \max_{0 \leq j \leq N-1} \vert{}\tilde{u}_j\vert{}$.
    - Et on teste : $r_{\text{im}} \leq \varepsilon \cdot \Vert{}\tilde{u}\Vert{}_\infty$
7. Si le point 6 est valider : $u_j = \operatorname{Re}(\tilde{u}_j)$ pour $j = 0, \dots, N-1$.

### Ce qui change pour $f$ L-périodique

On résoud $-u''(x) = f(x)$ sur $[0, L)$ avec $L \gt 0$ :
$$\frac{d^2}{dx^2}\, e^{2i\pi k x / L} = -\frac{4\pi^2 k^2}{L^2}\, e^{2i\pi k x / L}$$
Ce qui change dans l'algorithme :

- $x_j = j\,\dfrac{L}{N}$ (pas $h = \dfrac{L}{N}$) pour $j = 0, \dots, N-1$.
- Pour ($k \neq 0$) : le dénominateur devient $\dfrac{4\pi^2 \tilde{k}^2}{L^2}$, soit :
$$U_k = \frac{L^2\, F_k}{4\pi^2 \tilde{k}^2}$$

## Gestion du cas 2D

On définie la DFT 2D sur une grille de taille $N_x \times N_y$ par :
$$F_{k,l} = \sum_{j_x=0}^{N_x-1} \sum_{j_y=0}^{N_y-1} f_{j_x, j_y}\,
e^{-2i\pi \left(\frac{k j_x}{N_x} + \frac{l j_y}{N_y}\right)}$$

On a ainsi :
$$F_{k,l} = \sum_{j_x=0}^{N_x-1} \underbrace{\left(\sum_{j_y=0}^{N_y-1}
f_{j_x, j_y}\, e^{-2i\pi \frac{l j_y}{N_y}}\right)}_{G_{j_x, l}}
e^{-2i\pi \frac{k j_x}{N_x}}$$

Avec la FFT 1D on procède comme tel :
- À chaque ligne $j_x \in \{0, \dots, N_x - 1\}$ on applique la FFT (de taille
$N_y$).
- À chaque colonne $l \in \{0, \dots, N_y - 1\}$ on applique la FFT (de taille
$N_x$).

Astuce qui a l'air intéressante : après avoir agit sur les lignes on transpose la
matrice pour appliquer réappliquer la FFT sur des lignes contiguës puis on
retranspose. Le cout de transposition serait négligeable.

### Algorithme cas 2D

1. Construire la grille $f_{j_x, j_y} = f(j_x / N_x,\, j_y / N_y)$
pour $j_x = 0, \dots, N_x - 1$ et $j_y = 0, \dots, N_y - 1$.
2. **Test de $(0,0)$ :** calculer sur toute la grille

$$S = \sum_{j_x=0}^{N_x-1} \sum_{j_y=0}^{N_y-1} f_{j_x, j_y}, \qquad A = \sum_{j_x=0}^{N_x-1} \sum_{j_y=0}^{N_y-1} \lvert f_{j_x, j_y} \rvert$$

Vérifier $\lvert S \rvert \leq \varepsilon \cdot A$ (avec $\varepsilon = 10^{-10}$).

3. Appliquer ta FFT 1D sur chaque ligne de $f$ (pour obtenir $G$), puis sur chaque colonne de $G$ (pour obtenir $F$).
4. Poser $U_{0,0} = 0$. Et calculer pour les autres couples $(k,l) \neq (0,0)$, les $\tilde{k}$ (avec $N_x$) et $\tilde{l}$ (avec $N_y$) selon la règle $\tilde{k} = k$ si $k \leq \lfloor (N_x - 1)/2 \rfloor$, sinon $k - N_x$ (idem pour $\tilde{l}$ avec $N_y$), puis :

$$U_{k,l} = \frac{F_{k,l}}{4\pi^2 (\tilde{k}^2 + \tilde{l}^2)}$$

5. Appliquer FFTinv 1D sur chaque ligne de $U$, puis sur chaque colonne, pour
obtenir $\tilde{u}$.
6. Calculer $r_{\text{im}} = \max_{j_x, j_y} \lvert
\operatorname{Im}(\tilde{u}_{j_x, j_y}) \rvert$ et
$\lVert \tilde{u} \rVert_\infty = \max_{j_x, j_y} \lvert \tilde{u}_{j_x, j_y} \rvert$,
puis vérifier $r_{\text{im}} \leq \varepsilon \cdot \lVert \tilde{u} \rVert_\infty$.
7. Si le point 6 est validé, poser $u_{j_x, j_y} = \operatorname{Re}(\tilde{u}_{j_x, j_y})$ (et ajouter éventuellement une constante $c$ pour choisir la moyenne voulue).

*(Pour valider rapidement ton solveur 2D dès qu'il sera en place, un premier test idéal est $u_{\text{ex}}(x,y) = \sin(2\pi x)\cos(2\pi y)$, qui correspond à $f(x,y) = 8\pi^2 \sin(2\pi x)\cos(2\pi y)$.)*

### Ce qui change pour $f$ L-périodique

- On échantillonne sur $(j_x L_x / N_x,\, j_y L_y / N_y)$  
- La division spectrale devient :
$$U_{k,l} = \frac{F_{k,l}}{4\pi^2 \left(\dfrac{\tilde{k}^2}{L_x^2} + \dfrac{\tilde{l}^2}{L_y^2}\right)}, \qquad (k,l) \neq (0,0)$$

## (notes de GEMINI à valider et remettre au propre)

---

* **Complexité totale :** $N_x$ FFT de taille $N_y$ plus $N_y$ FFT de taille $N_x$,
soit **$\mathcal{O}\bigl(N_x N_y \log(N_x N_y)\bigr)$** — pour une grille carrée
$N \times N$, cela donne **$\mathcal{O}(N^2 \log N)$** au lieu de
$\mathcal{O}(N^4)$ pour une DFT 2D naïve.

---

### Passage de tes notes 1D à la 2D

| Élément | Version 1D (tes notes) | Version 2D (domaine $[0,1)^2$) |
| --- | --- | --- |
| **Équation** | $-u''(x) = f(x)$ | $-\Delta u(x,y) = -\left(\dfrac{\partial^2 u}{\partial x^2} + \dfrac{\partial^2 u}{\partial y^2}\right) = f(x,y)$ |
| **Mode de Fourier** | $e^{2i\pi k x}$ | $e^{2i\pi (k x + l y)}$ |
| **Équation spectrale** | $4\pi^2 k^2\,\hat{u}(k) = \hat{f}(k)$ | $4\pi^2 (k^2 + l^2)\,\hat{u}(k,l) = \hat{f}(k,l)$ |
| **Division spectrale** | $U_k = \dfrac{F_k}{4\pi^2 \tilde{k}^2}$, $k \neq 0$ | $U_{k,l} = \dfrac{F_{k,l}}{4\pi^2 (\tilde{k}^2 + \tilde{l}^2)}$, $(k,l) \neq (0,0)$ |
| **Mode singulier** | $k = 0$ ($F_0 = N\,\bar{f}$) | $(k,l) = (0,0)$ ($F_{0,0} = N_x N_y\,\bar{f}$) |
| **Test de compatibilité** | $\lvert S \rvert \leq \varepsilon A$ sur les $N$ points | $\lvert S \rvert \leq \varepsilon A$ sur les $N_x N_y$ points |
| **Moyenne imposée $\bar{u} = c$** | $U_0 = N c$ (ou $+c$ après `FFTinv`) | $U_{0,0} = N_x N_y c$ (ou $+c$ après `FFTinv` 2D) |
| **Équivalent diff. finies** | $4N^2 \sin^2\!\left(\frac{\pi \tilde{k}}{N}\right)$ | $4N_x^2 \sin^2\!\left(\frac{\pi \tilde{k}}{N_x}\right) + 4N_y^2 \sin^2\!\left(\frac{\pi \tilde{l}}{N_y}\right)$ |

*(Pour un domaine rectangulaire $[0, L_x) \times [0, L_y)$ différent du carré unité, il suffit de remplacer $\tilde{k}^2 + \tilde{l}^2$ par $\dfrac{\tilde{k}^2}{L_x^2} + \dfrac{\tilde{l}^2}{L_y^2}$.)*

**Trois points d'attention propres à la 2D :**

* **Un seul mode est interdit :** on a $\tilde{k}^2 + \tilde{l}^2 = 0 \iff (\tilde{k} = 0 \text{ et } \tilde{l} = 0)$. Les axes $(0, l)$ pour $l \neq 0$ et $(k, 0)$ pour $k \neq 0$ **ne sont pas singuliers** et doivent bien être divisés normalement.
* **Condition de compatibilité 2D :** par le théorème de la divergence et la périodicité sur les bords opposés, $\iint_{[0,1)^2} (-\Delta u)\,dx\,dy = 0$, donc $\hat{f}(0,0) = 0$. Comme en 1D, avec $\alpha = 1$, $F_{0,0} = \sum_{j_x, j_y} f_{j_x, j_y} = N_x N_y\,\bar{f}$, donc le test $\ell^1$ reste exactement $\lvert S \rvert \leq \varepsilon A$ sur toute la grille.
* **Fréquences de Nyquist multiples :** si $N_x$ et $N_y$ sont pairs, les trois modes $(N_x/2, 0)$, $(0, N_y/2)$ et $(N_x/2, N_y/2)$ ont tous $\tilde{k}^2 + \tilde{l}^2$ strictement positif et réel, et la symétrie hermitienne 2D est préservée sans traitement spécial.

## Comparaison avec les différences finies

Si je capte bien, pour comparer, il faut faire une discrétisation différences
finies et résoudre avec la FFT?

## Validation
