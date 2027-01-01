#!/bin/bash

set -e
trap 'rm -f /tmp/poisson-app /tmp/poisson-err1D /tmp/poisson-err2D' EXIT

mkdir -p dat

SRC="fonctions.cpp spectral.cpp ../complexe.cpp ../FTVector.cpp"

# Solutions calculees et exactes (dat/Fonction*.dat)
g++ -std=c++11 -O3 -Wall -Wextra -Wpedantic -Wno-sign-compare application.cpp $SRC -o /tmp/poisson-app && /tmp/poisson-app

# Erreurs en fonction de N (dat/Erreur*.dat)
g++ -std=c++11 -O3 -Wall -Wextra -Wpedantic -Wno-sign-compare err1D.cpp $SRC -o /tmp/poisson-err1D && /tmp/poisson-err1D
g++ -std=c++11 -O3 -Wall -Wextra -Wpedantic -Wno-sign-compare err2D.cpp $SRC -o /tmp/poisson-err2D && /tmp/poisson-err2D

# Graphes (erreur-1D.png et erreur-2D.png)
gnuplot plot_erreur.gp
