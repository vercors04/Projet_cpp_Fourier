set terminal pngcairo enhanced
set output "time-Meilleur-Bluestein.png"

set title "Comparaison des temps d'execution DFT et FFT - N=2^k-1"
set xlabel "N"
set ylabel "Temps (s)"

set key left top

set grid
set logscale x
set logscale y

# Constantes d'ajustement
a = 1e-8
b = 1e-7

# Complexites theoriques
f(x) = a*x**2
g(x) = b*x*log(x)/log(2)

plot "dat/time-DFT-QCQ2.dat" using 1:2 with linespoints title "DFT mesuree", \
     "dat/time-FFT-QCQ2.dat" using 1:2 with linespoints title "FFT mesuree", \
     f(x) with lines dashtype 2 title "O(N^2)", \
     g(x) with lines dashtype 2 title "O(N log N)"

set output

