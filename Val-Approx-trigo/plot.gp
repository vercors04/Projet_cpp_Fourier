set terminal pngcairo enhanced

set xlabel "N"
set ylabel "Erreur L2"

set grid
set logscale y

do for [i=1:3] {
    set output sprintf("erreursL2-f%d.png", i)
    set title sprintf("Erreur L2 en fonction de N (f%d)", i)
    plot sprintf("dat/func%d.dat", i) using 1:2 with linespoints title "Erreur L2"
}

set output
