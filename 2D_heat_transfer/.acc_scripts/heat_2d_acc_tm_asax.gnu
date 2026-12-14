set output "heat_2d_acc_tm.png"
set term png
set title "Execution Time, 2D Heat Transfer, ASA-X Cluster, OpenACC"
set grid
set xrange [32: 16384]
set logscale x 2
set xlabel "n, Active Data Points in X and Y Dimension";
set ylabel "Execution Time in Seconds";
set key center top;
plot "heat_2d_serial_tm.txt" with linespoints t "Serial Ref (ASA-X Arch)","heat_2d_acc_ampere_tm.txt" with linespoints t "NVIDIA Ampere GPU"

unset logscale x
set output "heat_2d_acc_var_it_tm.png"
set term png
set title "Execution Time, 16384 x 16384 2D Heat Transfer, ASA-X Cluster, OpenACC"
set xrange [1: 1000]
set xlabel "Total Number of Iterations";
plot "heat_2d_serial_var_iterations_tm.txt" with linespoints t "Serial Ref (ASA-X Arch)","heat_2d_acc_ampere_var_iterations_tm.txt" with linespoints t "NVIDIA Ampere GPU"
