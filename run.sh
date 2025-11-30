make -B
./boeba
echo "Build boeba"
gnuplot -persist <<EOF
set term dumb 100 40
plot "output.txt" with linespoints
EOF
gnuplot -e "set terminal png; set output 'out.png'; set style line 1 lc rgb '#0060ad' lw 1; plot 'output.txt' with lines"
echo "Plotted graph to output.png"
