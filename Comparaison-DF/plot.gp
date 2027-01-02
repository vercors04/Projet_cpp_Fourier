set terminal pngcairo
set logscale xy
set format y "10^{%L}"
set xrange [10:]
set key right center
set xlabel "N"
set ylabel "Erreur maximale"
set grid

set output "erreurs_df_1D.png"
plot "dat/Erreurs_df_1D.dat" using 1:2 with linespoints title "Spectral", \
     "dat/Erreurs_df_1D.dat" using 1:3 with linespoints title "Differences finies"

set output "erreurs_df_2D.png"
plot "dat/Erreurs_df_2D.dat" using 1:2 with linespoints title "Spectral", \
     "dat/Erreurs_df_2D.dat" using 1:3 with linespoints title "Differences finies"
