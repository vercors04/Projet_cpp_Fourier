#!/bin/bash

set -e  
cd "$(dirname "$0")"  
trap 'rm -f /tmp/complex-algo-pt2' EXIT  

g++ -std=c++11 -Wall -Wextra -Wpedantic complex-algo.cpp ../../complexe.cpp ../../FTVector.cpp ../../polynome.cpp -o /tmp/complex-algo-pt2 && /tmp/complex-algo-pt2

gnuplot plot.gp
