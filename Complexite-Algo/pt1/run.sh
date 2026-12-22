#!/bin/bash

set -e  #
cd "$(dirname "$0")"  
trap 'rm -f /tmp/complex-algo-pt1' EXIT 

g++ -std=c++11 -Wall -Wextra -Wpedantic complex-algo.cpp ../../complexe.cpp ../../FTVector.cpp -o /tmp/complex-algo-pt1 && /tmp/complex-algo-pt1

gnuplot plot.gp
gnuplot plot2.gp
gnuplot plot3.gp
