# Bioaccumulation of mercury in the hake 

## Project Description

Major pollutants such as mercury (Hg) are becoming increasingly common in the natural environment. They can therefore enter the food chain and start to accumulate gradually at different links. This means that these pollutants can have a very important impact on the different organisms living in each environment. The hake is one of the many fish that is affected by water contamination. The goal of our program is to determine the extent of the bioaccumulation of Hg in different habitats of the hake and show how it depends on its length and diet. For that, we use a differential equation that we solve to plot the relation between the mercury concentration in the hake and its age and length. The measurements that we found for the hake weight and its corresponding age are extracted with a function and then also used for the different functions solving the multiple variables of our main differential equation. Now that we have obtained the results for the equations, we stored them in a CSV file "results.csv". With the numerical values we can now solve the differential equation thanks to the function of "equ_diff.c". These results are also stored in "results.csv" and the file is then used in MATLAB to plot the graphs for the concentration of mercury according to the hake age and length, the biomagnification factor according to the hake age and three graphs representing the human health risk based on a weekly intake of hake for an average child, woman, and man. The whole code can be run thanks to the shell file.

### Input files

For our program to function, we need the hake's weight according to its age and the concentration of mercury in hake's prey from different regions around the world.  

For the weight/age's data of the hake, we took them from a scientific paper (page 78) [1]. However, the data were not available in the form of a file so we reported them by hand in a file called "merlu_age_poids(Feuil1).csv" placed in the folder "data". The file size is 255 bytes. 

For the concentration of mercury in the different prey of the hake, we had to select them from studies analyzing the concentration of mercury in various aquatic species.  
 
North Atlantic : As a juvenile, the hake eats mostly zooplankton. Then, as a teen, it eats mainly S. pilchardus-L. Finally as an adult, its food regime is mainly composed of M. poutassou-L (table 4) [2].
  
West Atlantic : As a juvenile, the hake eats mostly Nekton (8mm). Then, as a teen, it eats mainly Atlantic Mackerel. Finally as an adult, its food regime is mainly composed of Atlantic Herring (table 3) [3].   
 
Southeast Atlantic : As a juvenile, the hake eats mostly crustaceans (figure 5) [4]. Then, as a teen, it eats mainly Sardine. Finally as an adult, its food regime is mainly composed of Mackerel (table 4 on page 7) [5].
  
Southwest Atlantic: As a juvenile, the hake eats mostly zooplankton. Then, as a teen, it eats for the most part São Paulo Squid. Finally as an adult, its food regime is mainly composed of Rough Scad (page 60) [6].
  
We placed all these data in the folder "data", respectively in the files "North_Atlantic_cd.csv", "West_Atlantic_cd.csv", "Southeast_Atlantic_cd.csv" and "Southwest_Atlantic_cd.csv". The file sizes are respectively 17 bytes, 21 bytes, 15 bytes and 18 bytes. 


### Output files


We have two different types of results stored in the folder "results".

The results of hake_main.c are stored in the text file "results.csv". The file size is 11.1 KB.

The second part of our outputs is the different graphs and files obtained through MATLAB with the file "hake_graphs.m". These graphs are stored in the subfolder "figures".

The graphs hake_simulation_results.png size is 130 KB.

The bmf_vs_age.png graph size is 84.8 KB.

The human_risk.png graphs size is 114 KB.

The highest risk threshold that the concentration of mercury in the hake reaches is stored on a TXT file called "risk_summary.txt". This file size is 183 bytes. The average concentration of mercury in the hake body during his whole life is in the TXT file "average_Hg.txt" whose size is 320 bytes.


## Running the program

### Dependencies

Our code was tested on macOS and Windows and is compatible with Linux. We used the C/C++ compiler and the MATLAB R2026_a program, although our program works with versions as early as MATLAB R2018_a. There is no additional configuration needed to execute our code. Moreover, we used in C the libraries <stdio.h>, <math.h>, <stdlib.h> and we create a custom header file named "equations.h" containing our constants and functions. Finally, a Unix-Bash- compatible shell (e.g., zsh or bash on macOS, bash via Git Bash / MSYS2 on Windows, or bash on Linux) is required to run our file "run_prog.sh" placed in the folder "bin" . 

### Build

To use our program, it depends on the operating system that you have. For all the systems, you need to change the pathway in MATLAB_EXE by the one to access at MATLAB on your computer. If you work with Windows, you need to keep the command "export PATH="/c/msys64/ucrt64/bin:$PATH" " in order to use gcc. 
For macOs and Linux, you have to delete or put into comment the command "export PATH="/c/msys64/ucrt64/bin:$PATH". Moreover, in the terminal, you have to write "chmod +x bin/run_prog.sh" before running the program. 


### Execute

To execute our program, you need to write on the terminal the command :

cd bin

./run_prog.sh

or directly:

./bin/run_prog.sh

The results will appear in the folder "results".

This allows the program to be compiled and run at the same time.  

## Contributors

Salzmann Yuna & Thiervoz Marika

## Acknowledgments

### Data sources

[1] M. Kacher, “Le merlu du golfe de Gascogne et de la mer Celtique : croissance, répartition spatiale et bathymétrique, écologie alimentaire et assemblages,” Ifremer. [Online]. Available: https://archimer.ifremer.fr/doc/00000/1247/ 

[2] M. Harmelin-Vivien et al., “Differential biomagnification of PCB, PBDE, Hg and radiocesium in the food web of the European hake from the NW Mediterranean,” Mar. Pollut. Bull., vol. 64, no. 5, pp. 974–983, May 2012, doi: 10.1016/j.marpolbul.2012.02.014.

[3] G. Harding, J. Dalziel, and P. Vass, “Bioaccumulation of methylmercury within the marine food web of the outer Bay of Fundy, Gulf of Maine,” PLoS ONE, vol. 13, no. 7, Jul. 2018, doi: 10.1371/journal.pone.0197220. 

[4] M. Jairus, T. Nhiwatiwa, and J. A. Iitembu, “Heavy metal trophic transfer and human health risks in the northern Benguela Current ecosystem: a review with a focus on Cape hake species (Merluccius capensis and M. paradoxus),” Front. Fish Sci., vol. 4, Art. no. 1734136, Aug. 2026, doi: 10.3389/frish.2026.1734136.

[5] V. S. Somerset, “Mercury in fish: information for South Africa – a summary,” ResearchGate. [Online]. Available: https://www.researchgate.net/publication/343022004_Mercury_in_Fish_Information_for_South_Africa_-A_Summary

[6] E. Muto, L. Soares, J. Sarkis, M. Hortellani, M. Petti, and T. Corbisier, “Biomagnification of mercury through the food web of the Santos continental shelf, subtropical Brazil,” Mar. Ecol. Prog. Ser., vol. 512, pp. 55–69, Oct. 2014, doi: 10.3354/meps10892.

### Code

Our code isn't based on external existing code.

However, we used AI to enhance our code. In MATLAB, the functions "strrep" and "regexprep" were given by Claude AI in order to make our plots more readable. We also used it to help us create the files TXT and CSV to export our results from MATLAB to the folder "results". In C, to extract the data from the CSV files, the command "sscanf" was also given by Claude AI.  Claude AI and Gemini AI also helped us resolve multiple errors while running our program and enhance the structure of our code (avoid repetitions and in the structure of the .h file). 

For the shell structure, the extraction of the data from CSV files and the resolution of the differential equation with Euler's method, we referred to examples and exercises from the course. However, to adapt the shell for our code to function correctly, we used Gemini AI to mainly correct the definition of the MATLAB path.


