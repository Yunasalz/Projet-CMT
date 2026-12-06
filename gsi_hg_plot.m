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
BMF = C./Cd; %if BMF>1, there is more Hg in hake than in its food
subplot(2,2,1);
plot(age, BMF, '-o', 'LineWidth',1.5);
xlabel('Age (years)'); ylabel('Biomagnification factor (BMF)');
yline(1, '-k', 'threshold'); 
title('BMF vs Age');
grid on;

%Mercury weekly intake threshold
TVR = 1.3;
W_child= 25;
W_woman = 65;
W_man = 81;
Conc_max=(data.C);
Max_intake_child = TVR * W_child/Conc_max;
Max_intake_woman = TVR * W_woman/Conc_max;
Max_intake_man = TVR * W_man/Conc_max;


figure('Name', 'mercury weekly intake threshold', 'Color', 'white');
hold on 
yline(Max_intake_child, 'r--', 'Enfant (25 kg)', 'LineWidth', 1.5);
yline(Max_intake_woman, 'b--', 'Femme (65 kg)', 'LineWidth', 1.5);
yline(Max_intake_man,   'k--', 'Homme (81 kg)', 'LineWidth', 1.5);
plot(age, '-g','LineWidth', 1.5);
xlabel('Weight (W)'); ylabel('Concentration (C)');
title('Concentration C vs Weight W ')




