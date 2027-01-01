#!/bin/bash

set -e
trap 'rm -f /tmp/approx-poly' EXIT

mkdir -p dat

# Erreurs L2 en fonction de N (dat/func*.dat)
g++ -std=c++11 -O3 -Wall -Wextra -Wpedantic approx-poly.cpp ../complexe.cpp ../FTVector.cpp -o /tmp/approx-poly && /tmp/approx-poly

# Graphes (erreursL2-f*.png)
gnuplot plot.gp
