set output "heat_2d_MPI_OMP_1_ef_pc.png"
set term png
set title "Efficiency, 1 MPI Process 2D Heat Transfer, Picocluster"
set grid
set xrange[32:16384]
set logscale x 2
set xlabel "n, Active Data Points in X and Y Dimension";
set ylabel "Efficiency";
set key left top;
plot "heat_2d_MPI_OMP_1_1_ef.txt" with linespoints t "1 Thread/Process","heat_2d_MPI_OMP_1_2_ef.txt" with linespoints t "2 Threads/Process","heat_2d_MPI_OMP_1_3_ef.txt" with linespoints t "3 Threads/Process", "heat_2d_MPI_OMP_1_4_ef.txt" with linespoints t "4 Threads/Process"

