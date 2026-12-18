#!/bin/bash

set -e  # Arret si test/compilation echoue
trap 'rm -f /tmp/complexe-test' EXIT # Auppression de l'executable apres le test

# Compilation puis (&&) execution
g++ -std=c++11 -Wall -Wextra -Wpedantic complexe-test.cpp ../complexe.cpp -o /tmp/complexe-test && /tmp/complexe-test
