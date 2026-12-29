clc
clear all
close all

a = 0;   
b = 50;

[C_I_S_xvect, ~, C_I_S_dx, C_I_S_it_cnt] = secant(a,b,1e-12,@compute_impedance);
[C_I_B_xvect, ~, C_I_B_dx, C_I_B_it_cnt] = bisection(a,b,1e-12,@compute_impedance);
[C_T_S_xvect, ~, C_T_S_dx, C_T_S_it_cnt] = secant(a,b,1e-12,@compute_time);
[C_T_B_xvect, ~, C_T_B_dx, C_T_B_it_cnt] = bisection(a,b,1e-12,@compute_time);


figure(1);
hold on
plot(C_I_B_it_cnt, C_I_B_xvect);
plot(C_I_S_it_cnt, C_I_S_xvect);
ylabel('Root value')
xlabel('Number of iterations')
title('Root value vs number of iterations: Finding Impendance')
legend('bisection','secant');
set(gca,'yscale','log');
saveas(gcf,'Impendance roots','png')
hold off
figure(2);
hold on
plot(C_T_B_it_cnt, C_T_B_xvect);
plot(C_T_S_it_cnt, C_T_S_xvect);
ylabel('Root value');
xlabel('Number of iterations');
title('Root value vs number of iterations: Finding Time');
legend('bisection','secant');
saveas(gcf,'Time roots','png')
hold off
figure(3);
hold on
plot(C_I_B_it_cnt, C_I_B_dx);
plot(C_I_S_it_cnt, C_I_S_dx);
ylabel('Difference')
xlabel('Number of iterations')
title('Difference of continous root values vs number of iterations: Finding Impendence')
legend('bisection','secant');
saveas(gcf,'Impendance delta','png')
hold off
figure(4);
hold on
plot(C_T_B_it_cnt, C_T_B_dx);
plot(C_T_S_it_cnt, C_T_S_dx);
ylabel('Difference')
xlabel('Number of iterations')
title('Difference of continous root values vs number of iterations: Finding Time')
legend('bisection','secant');
saveas(gcf,'Time delta','png')
hold off


options = optimset('Display', 'iter');
fzero(@tan, 6, options);
fzero(@tan, 4.5, options);