
values = readtable('results/results.csv', 'Delimiter', ';');
names = strrep(regexprep(string(values.region), '^.*/|_cd\.csv$', ''), '_', ' ');
regions = unique(names, 'stable');
nR = numel(regions); %number of regions
colors = lines(nR); 

%Values extraction
for k = 1:nR
    s = sortrows(values(names==regions(k), :), 'age');
    R(k).name = regions(k);
    R(k).age = s.age;
    R(k).W= s.W;
    R(k).L= s.L;
    R(k).Cd=s.Cd;
    R(k).C=s.C;
    R(k).label = sprintf('%s (%g °C)', regions(k), s.temperature(1));
end

%Output directory for the generated figures
fig_dir = fullfile('results', 'figures');
if ~exist(fig_dir, 'dir')
    mkdir(fig_dir);
end

figure('Name', 'Hake Simulation Results', 'Color', 'white');

%Concentration vs age
subplot(1, 2, 1); 
hold on
for k = 1:nR
    C_age = R(k).C;
    plot(R(k).age, C_age, 'LineWidth', 2, 'Color', colors(k,:), 'DisplayName', R(k).label);
end
yline(0.10, '--g', 'no risk', 'HandleVisibility', 'off');
yline(0.3,  '--k', 'low risk', 'HandleVisibility', 'off');
yline(0.5,  '--r', 'moderate risk', 'HandleVisibility', 'off');
xlabel('Age (years)'); ylabel('C (µg Hg / g)');
title('Evolution of C according to age');
legend('Location', 'northwest'); 
grid on

% Average concentration per region
file_avg = fopen('results/average_Hg.txt', 'w');
if file_avg == -1
    error('Impossible d''ouvrir results/average_Hg.txt en écriture.');
end

fprintf(file_avg, 'Average C (µg Hg / g) per region:\n');
for k = 1:nR
    C_mean = mean(R(k).C, 'omitnan'); 
    fprintf('Region %s -> average C = %.4f µg Hg / g\n', R(k).name, C_mean);
    fprintf(file_avg, 'Region %s (%s) : %.4f µg Hg / g\n', R(k).name, R(k).label, C_mean);
end

fclose(file_avg);

% Concentration vs size
subplot(1, 2, 2); 
hold on

for k = 1:nR
    C_muscle_k= R(k).C/0.7; %conversion from whole body concentration to muscle concentration
    plot(R(k).L, C_muscle_k, 'LineWidth', 2, 'Color', colors(k,:), 'DisplayName', R(k).label);
end
xlabel('Size (cm)'); ylabel('C (µg Hg / g)');
title('Evolution of C on muscle according to size');
legend('Location', 'northwest'); 
grid on

exportgraphics(gcf, fullfile(fig_dir, 'hake_simulation_results.png'), 'Resolution', 200);

%Biomagnification factor
figure('Name','BMF', 'Color', 'white');
hold on;
for k = 1:nR
    BMF = R(k).C ./ R(k).Cd; % BMF = C/Cd
    plot(R(k).age, BMF, 'LineWidth',2,'Color', colors(k,:), 'DisplayName', R(k).label);
end
yline(1, '--k', 'BMF = 1', 'HandleVisibility', 'off');
xlabel('Age (years)'); 
ylabel('BMF');
title('Evolution of BMF according to age');
legend('Location', 'northwest'); 
grid on

exportgraphics(gcf, fullfile(fig_dir, 'bmf_vs_age.png'), 'Resolution', 200);

%Categorization of the regions between the different mercury thresholds
thresholds = [0.10, 0.30, 0.50, 2.00]; % µg/g ww
labels_seuils = {'no risk (<=0.10)','low risk (>= 0.10)','moderate risk (>= 0.30)', ...
    'high risk (>= 0.50)','severe risk (>= 2.00)'};
out_dir = 'results';
if ~exist(out_dir, 'dir')
    mkdir(out_dir);
end
file_risk = fopen(fullfile(out_dir, 'risk_summary.txt'), 'w');
for k = 1:nR
    C_max = max(R(k).C);
    categorie = labels_seuils{1};
    for s = 1:numel(thresholds)
        if C_max >= thresholds(s)
            categorie = labels_seuils{s+1};
        end
    end
    fprintf('Region %s -> %s\n', R(k).name, categorie);
    if file_risk ~= -1
        fprintf(file_risk, 'Region %s -> %s\n', R(k).name, categorie);
    end
end
if file_risk ~= -1
    fclose(file_risk);
end


%Human health risk based on weekly mercury intake
TRV= 1.3; %µg/kg/week, limit value of weekly mercury intake
BW=[25 65 80];%Weight of a child, woman, man in kg
profils = {'Child (25kg)','Woman (65kg)','Man (80kg)'};
portion = 120; %hypothetical weekly hake portion 

figure('Name', 'Human Risk', 'Color', 'white');
%proportion = proportion of the weekly mercury intake a portion of hake represents
for p = 1: numel(BW)
    subplot(1, numel(BW),p);
    hold on
    for k = 1:nR
        proportion = (R(k).C*portion ./BW(p))./TRV*100; %proportion = (C*portion/BW)/TRV*100
        plot(R(k).age, proportion, 'LineWidth',2,'Color',colors(k,:), 'DisplayName', R(k).label);
    end
    yline(100, '--r', 'Tolerable dose', 'LineWidth', 1.5, 'HandleVisibility', 'off');
    xlabel('Hake age (years)');
    ylabel('proportion of weekly tolerable dose');
    title(profils{p});
    grid on
    if p==1
        legend('Location','northwest');
    end
end

exportgraphics(gcf, fullfile(fig_dir, 'human_risk.png'), 'Resolution', 200);



