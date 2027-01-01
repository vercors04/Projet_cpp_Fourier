#!/bin/bash

set -e
trap 'rm -f /tmp/complex-algo-pt2' EXIT

mkdir -p dat

# Temps de calcul du produit naif et du produit par FFT (dat/time-*.dat)
g++ -std=c++11 -O3 -Wall -Wextra -Wpedantic complex-algo.cpp ../../complexe.cpp ../../FTVector.cpp ../../polynome.cpp -o /tmp/complex-algo-pt2 && /tmp/complex-algo-pt2

# Graphe (time.png)
gnuplot plot.gp
