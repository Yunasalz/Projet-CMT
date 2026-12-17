# Bioaccumulation of mercury in the hake 

## Project Description

Major pollutants such as mercury (Hg) are becoming increasingly common in the natural environment. They can therefore enter the food chain and start to accumulate gradually at different links. This means that these pollutants can have a very important impact on the different organisms living in each environment. The hake is one of the many fish that is affected by water contamination. The goal of our program is to determine the extent of the bioaccumulation of Hg in different habitats of the hake and show how it depends on its length and diet. For that, we use a differential equation that we resolved to plot the relation between the mercury concentration in the hake and its age and length. The measurements that we found for the hake weight and its corresponding age are extracted with a function and then also used for the different functions resolving the multiple variables of our main differential equation. Now that we have obtain the results for the equations, we stocked them in a CSV file "results.csv". With the numerical values we can now resolve the differential equation thanks to the function of "equ_diff.c". These results are also stocked in "results.csv" and the file is then used in MATLAB to plot the graphs for the concentration of mercury according to the hake age and length, the biomagnification factor according to the hake age and three graphs representing the human health risk based on a weekly intake of hake for an average child, woman, and man. The whole code can be run thanks to the shell file.

### Input files

For our program to function, we need the hake's weight according to its age and the concentration of mercury in hake's prey from different regions around the world.  

For the weight/age's data of the hake, we took them from a scientific paper (page 78) [1]. However, the data were not available in the form of a file so we reported them by hand in a file called "merlu_age_poids(Feuil1).csv" placed in the folder "data". 

For the concentration of mercury in the different prey of the hake, we had to select them from studies analyzing the concentration of mercury in various aquatic species.  
 
North Atlantic : As a juvenile, the hake eats mostly zooplankton. Then, as a teen, it eats mainly S. pilchardus-L. Finally as an adult, its food regime is mainly composed of M. poutassou-L (table 4) [2].
  
West Atlantic : As a juvenile, the hake eats mostly Nekton (8mm). Then, as a teen, it eats mainly Atlantic Mackerel. Finally as an adult, its food regime is mainly composed of Atlantic Herring (table 3) [3].   
 
Southeast Atlantic : As a juvenile, the hake eats mostly crustaceans (figure 5) [4]. Then, as a teen, it eats mainly Sardine. Finally as an adult, its food regime is mainly composed of Mackerel (table 4 on page 7) [5].
  
Southwest Atlantic: As a juvenile, the hake eats mostly zooplankton. Then, as a teen, it eats for the most part São Paulo Squid. Finally as an adult, its food regime is mainly composed of Rough Scad (page 60) [6].
  
We placed all these data in the folder "data", respectively in the files "North_Atlantic_cd.csv", "West_Atlantic_cd.csv", "Southeast_Atlantic_cd.csv" and "Southwest_Atlantic_cd.csv". 


### Output files


We have two different types of results. First, from our code on C, we obtain the results of our differential equation, the concentration of mercury in hake per region according to its age. It also includes the different parameters calculated by equations.c. They are the growth rates (G), the concentration of mercury in food (Cd), the ingestion rate (I), the elimination rate of Hg from fish (E) and the daily loss of Hg to the gonads per day (K). These results are stored in the text file "results.csv" with the name of the region and the average temperature of the water where the hake lives. 
The second part of our outputs is the different graphs obtained through MATLAB with the file "hake_graphs.m". The main graphs show the mercury concentration in hake as a function of age and length. Each of these two graphs contains four curves, corresponding to mercury levels in relation to the hake's habitat zones. We also compare them to mercury risk categories to show the real extent of bioaccumulation. For each regions a part of our code in MATLAB determines the highest threshold that the concentration of mercury in the hake reaches. It is stocked on a TXT file called "risk_summary.txt". We also calculated the average concentration of mercury in the hake body during his whole life in the TXT file "average_Hg.txt" to compare more easily the regions.
Another graph is for the biomagnification factor (BMF), it is plotted against time to see when the concentration of mercury in the fish exceeds that of their prey. The threshold in this case is when C equals Cd, because higher than that, it means that there is a bioaccumulation of mercury. The last three graphs show the percentage of the weekly tolerable mercury intake represented by a single 120g portion of hake as a function of the hake age. The first one is for a child, the second a woman and the last for a man. The toxicological reference value for mercury intake is 1.3 µg Hg /g and we used it as a threshold in the graphs. 

### Report

Templates for .tex and .odt formats are provided in "docs/". The formatting can be changed, but the sections should remain the same. The final report should be placed in "docs/" as "report.pdf".

## Running the program

### Dependencies

Our code was tested on macOS and Windows and is compatible with Linux. We used the compiler C/C++ and the program Matlab R2026_a (no additional configuration is needed). Moreover, we used on C the libraries <stdio.h>, <math.h>, <stdlib.h> and we create one specific to our code with all the constants and the fonctions that we create named "equations.h". Finally, a Unix-Bash- compatible shell (e.g., zsh or bash on macOS, bash via Git Bash / MSYS2 on Windows, or bash on Linux) is required to run our file "run_prog.sh" placed in the folder "bin" . 

### Build

To use our program, it depends on the exploitation system that you have. For all the system, you need to change the pathway in MATLAB_EXE by the one to access at Matlab on your computer. If you work with Windows, you need to let the command "export PATH="/c/msys64/ucrt64/bin:$PATH" " in order to use gcc. 
For MacOs and Linux, you have to delete or put into comment the command "export PATH="/c/msys64/ucrt64/bin:$PATH". Moreover, in the terminal, you have to write "chmod +x bin/run_prog.sh" before running the program. 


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

[1] M. Kacher, « Le merlu du golfe de Gascogne et de la mer Celtique : croissance, répartition spatiale et bathymétrique, écologie alimentaire et assemblages », Ifremer, https://archimer.ifremer.fr/doc/00000/1247/ 

[2] M. Harmelin-Vivien et al., « Differential biomagnification of PCB, PBDE, Hg and radiocesium in the food web of the European hake from the NW Mediterranean », Mar. Pollut. Bull., vol. 64, no 5, p. 974‑983, mai 2012. https://doi.org/10.1016/j.marpolbul.2012.02.014

[3] G. Harding, J. Dalziel et P. Vass, « Bioaccumulation of methylmercury within the marine food web of the outer Bay of Fundy, Gulf of Maine », PLoS ONE, vol. 13, no 7, juil. 2018.  https://doi.org/10.1371/journal.pone.0197220 

[4] M. Jairus, T. Nhiwatiwa et J. A. Iitembu, « Heavy metal trophic transfer and human health risks in the northern Benguela Current ecosystem: a review with a focus on Cape hake species (Merluccius capensis and M. paradoxus) », Front. Fish Sci., vol. 4, Art. no 1734136, août 2026 https://doi.org/10.3389/frish.2026.1734136 

[5] V. S. Somerset, « Mercury in fish: information for South Africa – a summary », ResearchGate https://www.researchgate.net/publication/343022004_Mercury_in_Fish_Information_for_South_Africa_-A_Summary

[6] E. Muto, L. Soares, J. Sarkis, M. Hortellani, M. Petti et T. Corbisier, « Biomagnification of mercury through the food web of the Santos continental shelf, subtropical Brazil », Mar. Ecol. Prog. Ser., vol. 512, p. 55‑69, oct. 2014. https://doi.org/10.3354/meps10892

### Code

Our code isn't based on external existing code.

However, we used AI to enhance our code. On MATLAB, the functions "strrep" and "regexprep" were given by Claude AI in order to make our plots more readable. We also used it to help us create the files TXT and CSV to export our results from MATLAB to the folder "results". On C, to extract the data from the CSV files, the command "sscanf" was also given by Claude AI.  Claude AI and Gemini AI also helped us resolve multiple errors while running our program and enhance the structure of our code (avoid repetitions and in the structure of the .h file). 

For the shell structure, the extraction of the data from CSV files and the resolution of the differential equation with Euler's method, we referred to examples and exercise from the course. However, to adapt the shell for our code to function correctly, we used Gemini AI to mainly correct the definition of the MATLAB path.


