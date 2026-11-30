set output "heat_2d_MPI_OMP_16_sp_pc.png"
set term png
set title "Speedup, 16 MPI Processes 2D Heat Transfer, Picocluster"
set grid
set xrange[32:16384]
set logscale x 2
set xlabel "n, Active Data Points in X and Y Dimension";
set ylabel "Relative Speedup";
set key left top;
plot "heat_2d_MPI_OMP_16_1_sp.txt" with linespoints t "1 Thread/Process","heat_2d_MPI_OMP_16_2_sp.txt" with linespoints t "2 Threads/Process","heat_2d_MPI_OMP_16_3_sp.txt" with linespoints t "3 Threads/Process", "heat_2d_MPI_OMP_16_4_sp.txt" with linespoints t "4 Threads/Process"

