#!/bin/bash

set -e
trap 'rm -f /tmp/comparaison-df' EXIT

mkdir -p dat

SRC="df.cpp ../Application-Poisson/fonctions.cpp ../Application-Poisson/spectral.cpp ../complexe.cpp ../FTVector.cpp"

g++ -std=c++11 -O3 -Wall -Wextra -Wpedantic -Wno-sign-compare comparaison.cpp $SRC -o /tmp/comparaison-df && /tmp/comparaison-df

gnuplot plot.gp
