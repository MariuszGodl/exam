clc
clear all
close all

load P_ref;
n = 5;
start = 1;
every = 1;
to = 1000;

m = []; t = []; s = []; mc = []; err_m = []; err_t = []; err_s = []; err_mc = [];


for i=start:every:to
    m(end+1)=midpoint(@density,0,5,i);
    err_m(end+1)=abs(P_ref - m(end));

    t(end+1)=trapezoidal(@density,0,5,i);
    err_t(end+1)=abs(P_ref - t(end));

    s(end+1)=simpson(@density,0,5,i);
    err_s(end+1)=abs(P_ref - s(end));

    mc(end+1)=montecarlo(@density,0,5,i);
    err_mc(end+1)=abs(P_ref - mc(end));
end



figure(1)

loglog(start:every:to, err_m)
hold on
loglog(start:every:to, err_t)
loglog(start:every:to, err_s)
loglog(start:every:to, err_mc)
ylabel('Error')
xlabel('Number of iterations')
title('Error vs number of iterations for every method')
legend('midpoint','trapezoidal','simpson', 'monte carlo');
saveas(gcf,'Error_plot','png')
hold off


N = 10000000;

tic
midpoint(@density,0,5,N);
time(1) = toc;
tic
trapezoidal(@density,0,5,N);
time(2) = toc;
tic
simpson(@density,0,5,N);
time(3) = toc;
tic
montecarlo(@density,0,5,N);
time(4) = toc;

figure(2)
bar(time);
ylabel('Time')
xlabel('Methods')
text(0.8,0.3,'midpoint')
text(1.75,0.3,'trapezoidal')
text(2.75,0.3,'simpson')
text(3.8,0.3,'monte carlo')
saveas(gcf,'Time_plot','png')