%ici faut d'abord faire le plot pour le GSI hold on et faire celui pour la
%concentration de Hg hold off le faire avec le shell

values = readtable('results.csv', 'Delimiter', ';');
%disp(head(T,3));
names = strrep(regexprep(string(values.region), '^.*/|_cd\.csv$', ''), '_', ' ');
regions = unique(names, 'stable');
nR = numel(regions);
colors = lines(nR);

for k = 1:nR
    s = sortrows(values(names==regions(k), :), 'age');
    R(k).name = regions(k);
    R(k).age = s.age;
    R(k).W= s.W;
    R(k).Cd=s.Cd;
    R(k).C=s.C;
    R(k).label = sprintf('%s (%g °C)', regions(k), s.temperature(1));


figure('Name', 'Hake Simulation Results', 'Color', 'white');
%Concentration vs age
subplot(1, 2, 1); 
hold on
for k = 1:nR
    plot(R(k).age, R(k).C, 'LineWidth', 2, 'Color', couleurs(k,:), 'Display', D(k).label);
end
xlabel('Age (years)'); ylabel('C (ug Hg / g)');
title('Evolution of C according to age');
legend('Location', 'northwest'); 
grid on

% Concentration vs weight
subplot(1, 2, 2); 
hold on
for k = 1:nR
    plot(R(k).W, R(k).C, 'LineWidth', 2, 'Color', couleurs(k,:), 'Display', D(k).label);
end
xlabel('Weight (g)'); ylabel('C (ug Hg / g)');
title('Evolution of C according to weight');
legend('Location', 'northwest'); 
grid on

%subplot(2, 2, 1);
%plot(age, C, '-b', 'LineWidth', 1.5);
%xlabel('Age'); ylabel('Concentration (C)');
%title('Evolution of C according to age');
%grid on;

% Concentration selon le poids
%subplot(2, 2, 2);
%plot(W, C, '-r', 'LineWidth', 1.5);
%xlabel('Weight (W)'); ylabel('Concentration (C)');
%title('Concentration C vs Weight W');
%grid on;

% Concentration selon l'ingestion
%subplot(2, 2, 3);
%plot(I, C, '-m', 'LineWidth', 1.5);
%xlabel('Ingestion rate (I)'); ylabel('Concentration (C)');
%title('Concentration C vs Ingestion rate I');
%grid on;

% Ingestion selon le poids 
%subplot(2, 2, 4);
%plot(W, I, '-g', 'LineWidth', 1.5);
%xlabel('Weight (W)'); ylabel('Ingestion rate (I)');
%title('Ingestion rate I vs Weight W');
%grid on;

%figure('Name', 'Consequence of results', 'Color', 'white');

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




