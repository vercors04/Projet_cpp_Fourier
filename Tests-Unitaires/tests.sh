#!/bin/bash

set -e  # Arret si test/compilation echoue
trap 'rm -f /tmp/complexe-test /tmp/ftvector-test /tmp/polynome-test' EXIT # Auppression de l'executable apres le test

# Compilation puis (&&) execution
g++ -std=c++11 -Wall -Wextra -Wpedantic complexe-test.cpp ../complexe.cpp -o /tmp/complexe-test && /tmp/complexe-test

g++ -std=c++11 -Wall -Wextra -Wpedantic ftvector-test.cpp ../complexe.cpp ../FTVector.cpp -o /tmp/ftvector-test && /tmp/ftvector-test

g++ -std=c++11 -Wall -Wextra -Wpedantic polynome-test.cpp ../complexe.cpp ../FTVector.cpp ../polynome.cpp -o /tmp/polynome-test && /tmp/polynome-test