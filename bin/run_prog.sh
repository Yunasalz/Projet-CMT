MATLAB_EXE="/c/Program Files\MATLAB\R2026a\bin\matlab.exe" 

cd "$(dirname "$0")" 
export PATH="/c/msys64/ucrt64/bin:$PATH" 

gcc -Wall -O2 -o hake_main.exe ../src/hake_main.c ../src/equations.c ../src/equ_diff.c -lm 
(cd .. && ./bin/hake_main.exe && mv -f results.csv results/results.csv)
"$MATLAB_EXE" -nosplash -nodesktop -r "cd('..'); addpath('src'); gsi_hg_plot; pause;"