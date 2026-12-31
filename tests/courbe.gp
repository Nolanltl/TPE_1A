cat > tests/courbe.gp << 'EOF'
set terminal png size 800,600
set output "build/courbe.png"
set xlabel "m"
set ylabel "temps (s)"
set logscale xy
set key left top
# la référence en m^4 passe par le dernier point mesuré
stats "build/temps.dat" using 1:3 nooutput
c = STATS_max_y / STATS_max_x**4
plot "build/temps.dat" using 1:3 with linespoints title "mesure", c*x**4 title "c.m^4"
EOF
gnuplot tests/courbe.gp
code build/courbe.png