set terminal pngcairo enhanced
set output "erreursL2-f3.png"

set title "Erreur L2 en fonction de N"
set xlabel "N"
set ylabel "Erreur L2"

set grid
set logscale y

plot "func3.dat" using 1:2 with linespoints \
     title "Erreur L2"
