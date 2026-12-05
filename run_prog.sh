alias matlab="/c/Program Files\MATLAB\R2026a\bin\matlab.exe"

gcc -Wall -O2 -o hake_main.exe hake_main.c equations.c equ_diff.c -lm
./hake_main.exe > results.txt
matlab -nosplash -nodesktop -r "gsi_hg_plot; pause;"