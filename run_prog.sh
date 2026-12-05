alias matlab="/c/Program Files\MATLAB\R2026a\bin\matlab.exe"

gcc -Wall -O2 -o struct_projet struct_projet.c equations.c equ_diff.c -lm
./struct_projet > results.txt
matlab -batch "gsi_hg_plot"