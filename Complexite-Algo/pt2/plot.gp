set terminal pngcairo enhanced
set output "time.png"

set title "Comparaison des temps d'execution prodNaif et prodFFT"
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

plot "dat/time-prodNaif.dat" using 1:2 with linespoints title "prodNaif mesure", \
     "dat/time-prodFFT.dat" using 1:2 with linespoints title "prodFFT mesure", \
     f(x) with lines dashtype 2 title "O(N^2)", \
     g(x) with lines dashtype 2 title "O(N log N)"

set output

