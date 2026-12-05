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

% Concentration selon la croissance
subplot(2, 2, 4);
plot(G, C, '-g', 'LineWidth', 1.5);
xlabel('Growth rate (G)'); ylabel('Concentration (C)');
title('Concentration C vs Growth rate G');
grid on;

