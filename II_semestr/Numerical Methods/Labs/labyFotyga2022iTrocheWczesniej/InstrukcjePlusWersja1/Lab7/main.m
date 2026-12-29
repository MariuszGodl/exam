%main
clear
clc
x = linspace(0,20,100);
D = density(x);
%plot(x,D)
load P_ref;
%midpoint
p=[];
t=[];
mc=[];
s=[];
errm=[];
errt=[];
errmc=[];
errs=[];
time=[];

tic
for i=5:50:10000
    p(end+1) = midpoint(@density,0,5,i);
    errm(end+1) = abs(P_ref - p(end));
end
toc;
time(1)=toc;

tic
for i=5:50:10000
    t(end+1) = trapezoidal(@density,0,5,i);
    errt(end+1) = abs(P_ref - t(end));
end
toc;
time(2)=toc;

tic
for i=5:50:10000
    mc(end+1) = monte_carlo(@density,0,5,i);
    errmc(end+1) = abs(P_ref - mc(end));
end 
toc;
time(3)=toc;

tic
for i=5:50:10000
    s(end+1) = simpson(@density,0,5,i);
    errs(end+1) = abs(P_ref - s(end));
end
toc;
time(4)=toc;


figure(1)
loglog(5:50:10000, errm)
hold on
%title('Midpoint rule')
%saveas(gcf,'midpoint1.png');

%figure(2)
loglog(5:50:10000, errt)
%title('Trapezoidal method')
%saveas(gcf,'trapezoidal1.png');

%figure(3)
loglog(5:50:10000, errmc)
%title('Monte Carlo method')
%saveas(gcf,'montecarlo1.png');

%figure(4)
loglog(5:50:10000, errs)
%title('Simpson method')
%saveas(gcf,'simpson1.png');
legend('Midpoint rule','Trapezoidal method','Monte Carlo method','Simpson method');
hold off

%execution time of algorithm (N=10000000)
figure(2)
bar(time)
ylabel('time')
xlabel('methods')
text(0.8,0.3,'midpoint')
text(1.75,0.3,'trapezoidal')
text(2.75,0.3,'monte carlo')
text(3.8,0.3,'simpson')