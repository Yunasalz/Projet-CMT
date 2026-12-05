alias matlab="/c/Program Files\MATLAB\R2026a\bin\matlab.exe"

gcc -Wall -O2 -o hake_main hake_main.c equations.c equ_diff.c -lm
./hake_main > results.txt
matlab -batch "gsi_hg_plot"