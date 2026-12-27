#!/bin/bash

set -e
trap 'rm -f /tmp/complex-algo-pt1' EXIT

# Temps de calcul de la DFT et de la FFT (time-*.dat)
g++ -std=c++11 -Wall -Wextra -Wpedantic complex-algo.cpp ../../complexe.cpp ../../FTVector.cpp -o /tmp/complex-algo-pt1 && /tmp/complex-algo-pt1

# Graphes (time*.png)
gnuplot plot.gp
gnuplot plot2.gp
gnuplot plot3.gp
