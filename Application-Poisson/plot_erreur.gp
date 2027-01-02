set terminal pngcairo
set logscale y
set grid

set output "erreur-1D.png"
plot "dat/Erreur1.dat" with linespoints, "dat/Erreur2.dat" with linespoints, "dat/Erreur3.dat" with linespoints

set output "erreur-2D.png"
plot "dat/Erreur4.dat" with linespoints, "dat/Erreur5.dat" with linespoints, "dat/Erreur6.dat" with linespoints
