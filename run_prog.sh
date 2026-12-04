alias matlab=/usr/local/bin/matlab

gcc -Wall -O2 -o struct_projet struct_projet.c equations.c equ_diff.c -lm
./struct_projet > results.txt
matlab -batch "gsi_hg_plot"