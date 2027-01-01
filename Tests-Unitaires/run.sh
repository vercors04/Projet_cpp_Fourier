#!/bin/bash

set -e
trap 'rm -f /tmp/complexe-test /tmp/ftvector-test /tmp/polynome-test' EXIT

# Tests de la classe Complexe
g++ -std=c++11 -O3 -Wall -Wextra -Wpedantic complexe-test.cpp ../complexe.cpp -o /tmp/complexe-test && /tmp/complexe-test

# Tests de la classe FTVector (DFT, FFT et inverses)
g++ -std=c++11 -O3 -Wall -Wextra -Wpedantic ftvector-test.cpp ../complexe.cpp ../FTVector.cpp -o /tmp/ftvector-test && /tmp/ftvector-test

# Tests de la classe Polynome (produit naif et par FFT)
g++ -std=c++11 -O3 -Wall -Wextra -Wpedantic polynome-test.cpp ../complexe.cpp ../FTVector.cpp ../polynome.cpp -o /tmp/polynome-test && /tmp/polynome-test
