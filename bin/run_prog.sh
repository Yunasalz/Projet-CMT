alias matlab="/c/Program Files\MATLAB\R2026a\bin\matlab.exe"

cd "$(dirname "$0")"

gcc -Wall -O2 -o bin/hake_main.exe src/hake_main.c src/equations.c src/equ_diff.c -lm
./bin/hake_main.exe > results/results.txt
matlab -nosplash -nodesktop -r "addpath('src');gsi_hg_plot; pause;"