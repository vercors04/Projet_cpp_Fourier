#!/bin/bash

set -e
cd "$(dirname "$0")"
trap 'rm -f /tmp/approx-poly' EXIT

g++ -std=c++11 -Wall -Wextra -Wpedantic approx-poly.cpp ../complexe.cpp ../FTVector.cpp -o /tmp/approx-poly && /tmp/approx-poly

gnuplot plot.gp
