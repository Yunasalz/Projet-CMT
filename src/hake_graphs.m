
values = readtable('results/results.csv', 'Delimiter', ';');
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
end

figure('Name', 'Hake Simulation Results', 'Color', 'white');
%Concentration vs age
subplot(1, 2, 1); 
hold on
for k = 1:nR
    plot(R(k).age, R(k).C, 'LineWidth', 2, 'Color', colors(k,:), 'DisplayName', R(k).label);
end
yline(0.10, '--g', 'no risk', 'HandleVisibility', 'off');
yline(0.3,  '--k', 'low risk', 'HandleVisibility', 'off');
yline(0.5,  '--r', 'moderate risk', 'HandleVisibility', 'off');
yline(2,    '--m', 'high risk', 'HandleVisibility', 'off');
xlabel('Age (years)'); ylabel('C (ug Hg / g)');
title('Evolution of C according to age');
legend('Location', 'northwest'); 
grid on

% Concentration vs weight
subplot(1, 2, 2); 
hold on
for k = 1:nR
    plot(R(k).W, R(k).C, 'LineWidth', 2, 'Color', colors(k,:), 'DisplayName', R(k).label);
end
xlabel('Weight (g)'); ylabel('C (ug Hg / g)');
title('Evolution of C according to weight');
legend('Location', 'northwest'); 
grid on

%Biomagnification factor
figure('Name','BMF', 'Color', 'white');
hold on;
for k = 1:nR
    BMF = R(k).C ./ R(k).Cd;
    plot(R(k).age, BMF, 'LineWidth',2,'Color', colors(k,:), 'DisplayName', R(k).label);
end
yline(1, '--k', 'BMF = 1', 'HandleVisibility', 'off');
xlabel('Age (years)'); 
ylabel('BMF = C / Cd');
title('Evolution of BMF according to age');
legend('Location', 'northwest'); 
grid on

%Dépasser valeur de ref
thresholds = [0.10, 0.30, 0.50, 2.00]; % ug/g ww
labels_seuils = {'no risk (<=0.10)','low risk (>= 0.10)','moderate risk (>= 0.30)', ...
    'high risk (>= 0.50)','severe risk (>= 2.00)'};
for k = 1:nR
    C_max = max(R(k).C);
    categorie = labels_seuils{1};
    for s = 1:numel(thresholds)
        if C_max >= thresholds(s)
            categorie = labels_seuils{s+1};
        end
    end
    fprintf('Region %s -> %s\n', R(k).name, categorie);
end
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


%Mercury weekly intake threshold
TRV= 1.3; %ug/kg/week, limit value of mercury intake
BW=[25 65 80];%Weight of a child, woman, man kg
profils = {'Child (25kg)','Woman (65kg)', 'Man(80kg)'};
portion = 120; %weekly portion of hake -> HYPOTHESIS !!! in g
 %pourcentage que représente 
%une portion de merlu par rapport au max total de mercure intake par
%semaine
figure('Name', 'Human Risk', 'Color', 'white');
for p = 1: numel(BW)
    subplot(1, numel(BW),p);
    hold on
    for k = 1:nR
        proportion = (R(k).C*portion ./BW(p))./TRV*100;
        plot(R(k).age, proportion, 'LineWidth',2,'Color',colors(k,:), 'DisplayName', R(k).label);
    end
    yline(100, '--r', 'Tolerable dose','LineWidth', 1.5);
    xlabel('Hake age (years)');
    ylabel('proportion of weekly tolerable dose');
    title(profils{p});
    grid on
    if p==1
        legend('Location','northwest');
    end
end




