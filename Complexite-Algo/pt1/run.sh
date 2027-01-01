#!/bin/bash

set -e
trap 'rm -f /tmp/complex-algo-pt1' EXIT

mkdir -p dat

# Temps de calcul de la DFT et de la FFT (dat/time-*.dat)
g++ -std=c++11 -O3 -Wall -Wextra -Wpedantic complex-algo.cpp ../../complexe.cpp ../../FTVector.cpp -o /tmp/complex-algo-pt1 && /tmp/complex-algo-pt1

# Graphes (time*.png)
gnuplot plot.gp
gnuplot plot2.gp
gnuplot plot3.gp
