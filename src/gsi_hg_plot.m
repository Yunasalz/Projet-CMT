%ici faut d'abord faire le plot pour le GSI hold on et faire celui pour la
%concentration de Hg hold off le faire avec le shell

data = readtable('results.txt', 'FileType', 'text', 'Delimiter', ';');

age = data.age;
W   = data.W;
I   = data.I;
G   = data.G;
GSI = data.GSI;
E   = data.E;
K   = data.K;
Cd  = data.Cd;
C   = data.C;

figure('Name', 'Hake Simulation Results', 'Color', 'white');

% Concentration selon l'âge
subplot(2, 2, 1);
plot(age, C, '-b', 'LineWidth', 1.5);
xlabel('Age'); ylabel('Concentration (C)');
title('Evolution of C according to age');
grid on;

% Concentration selon le poids
subplot(2, 2, 2);
plot(W, C, '-r', 'LineWidth', 1.5);
xlabel('Weight (W)'); ylabel('Concentration (C)');
title('Concentration C vs Weight W');
grid on;

% Concentration selon l'ingestion
subplot(2, 2, 3);
plot(I, C, '-m', 'LineWidth', 1.5);
xlabel('Ingestion rate (I)'); ylabel('Concentration (C)');
title('Concentration C vs Ingestion rate I');
grid on;

% Ingestion selon le poids 
subplot(2, 2, 4);
plot(W, I, '-g', 'LineWidth', 1.5);
xlabel('Weight (W)'); ylabel('Ingestion rate (I)');
title('Ingestion rate I vs Weight W');
grid on;

figure('Name', 'Consequence of results', 'Color', 'white');

%Pour voir l'impact du regime alimentaire
BMF = C(2:end)./Cd(1:end-1); %if BMF>1, there is more Hg in hake than in its food
subplot(2,2,1);
plot(age(2:end), BMF, '-o', 'LineWidth',1.5);
xlabel('Age (years)'); ylabel('Biomagnification factor (BMF)');
yline(1, '-k', 'threshold'); 
title('BMF vs Age');
grid on;

%Mercury weekly intake threshold
TRV= 1.3; %ug/kg/week, limit value of mercury intake
BW=[25,65,80]; %Weight of a child, woman, man kg
portion = 120; %weekly portion of hake -> HYPOTHESIS !!! in g
proportion = (C * portion ./ BW) ./TRV *100 ; %pourcentage que représente 
%une portion de merlu par rapport au max total de mercure intake par
%semaine
subplot(2,2,2);
plot(age,proportion, '-s','LineWidth',1.5);
legend('Child', 'Woman', 'Man');
xlabel('Age (years)');
ylabel('% of weekly recommanded intake of Hg');
title('% vs Age');
grid on;




