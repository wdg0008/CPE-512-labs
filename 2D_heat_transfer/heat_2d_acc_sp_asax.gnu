set output "heat_2d_acc_sp.png"
set term png
set title "Speedup, 2D Heat Transfer, ASA-X Cluster, OpenACC"
set grid
set xrange [32: 16384]
set logscale x 2
set xlabel "n, Active Data Points in X and Y Dimension";
set ylabel "Speedup (Relative to Single Core CPU)";
set key center top;
plot "heat_2d_ampere_sp.txt" with linespoints t "NVIDIA Ampere GPU"

unset logscale x
set output "heat_2d_acc_var_it_sp.png"
set term png
set title "Speedup, 16384 x 16384 2D Heat Transfer, ASA-X Cluster, OpenACC"
set xrange [1: 1000]
set xlabel "Total Number of Iterations";
plot "heat_2d_ampere_var_iterations_sp.txt" with linespoints t "NVIDIA Ampere GPU"
