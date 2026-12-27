set terminal pngcairo
set logscale y

set output "erreur-1D.png"
plot "Erreur1.dat" with linespoints, "Erreur2.dat" with linespoints, "Erreur3.dat" with linespoints

set output "erreur-2D.png"
plot "Erreur4.dat" with linespoints, "Erreur5.dat" with linespoints, "Erreur6.dat" with linespoints