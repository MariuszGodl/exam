clc
clear all
close all

warning('off','all')
%% Task 1

% The best method is approximation

%% Task 2

load("trajectory1.mat", "x", "y", "z","n")

N = 50;
[ ~, xa ] = polynomial_approx(n,x,N);  % approximation 'x'.
[ ~, ya ] = polynomial_approx(n,y,N);  % approximation 'y'.
[ ~, za ] = polynomial_approx(n,z,N);  % approximation 'z'.

figure(1);
plot3(x,y,z,'o')
grid on
axis equal
hold on
plot3(xa,ya,za,'lineWidth',4)
hold off
saveas(gcf,'188941_Oskar_task2','png')

%% Task 3

load("trajectory2.mat", "x", "y", "z","n")
N = 50;
[ ~, xa ] = polynomial_approx(n,x,N);  % approximation 'x'.
[ ~, ya ] = polynomial_approx(n,y,N);  % approximation 'y'.
[ ~, za ] = polynomial_approx(n,z,N);  % approximation 'z'.

figure(2);
plot3(x,y,z,'o')
grid on
axis equal
hold on
plot3(xa,ya,za,'lineWidth',4)
hold off
saveas(gcf,'188941_Oskar_task3','png')

%% Task 4
N = 71;
M = length(n);
err = zeros(N);
for i = 1:N
    [ ~, xa ] = polynomial_approx(n,x,i);  % approximation 'x'.
    [ ~, ya ] = polynomial_approx(n,y,i);  % approximation 'y'.
    [ ~, za ] = polynomial_approx(n,z,i);  % approximation 'z'.
    errx = (sqrt(sum((x - xa) .^ 2))) / M;
    erry = (sqrt(sum((y - ya) .^ 2))) / M;
    errz = (sqrt(sum((z - za) .^ 2))) / M;
    err(i) = errx + erry + errz;
end
figure(3);
semilogy(err);
saveas(gcf,'188941_Oskar_task4','png')

%% Task 5

load("trajectory1.mat", "x", "y", "z","n")
[ xa ] = aprox_tryg(N,n,x);  % approximation 'x'.
[ ya ] = aprox_tryg(N,n,y);  % approximation 'y'.
[ za ] = aprox_tryg(N,n,z);  % approximation 'z'.
figure(4);
grid on
axis equal
plot3(xa,ya,za,'lineWidth',4)
saveas(gcf,'188941_Oskar_task5_1','png')

load("trajectory2.mat", "x", "y", "z","n")
[ xa ] = aprox_tryg(N,n,x);  % approximation 'x'.
[ ya ] = aprox_tryg(N,n,y);  % approximation 'y'.
[ za ] = aprox_tryg(N,n,z);  % approximation 'z'.
figure(4);
grid on
axis equal
plot3(xa,ya,za,'lineWidth',4)
saveas(gcf,'188941_Oskar_task5_2','png')

%% Task 6

load("trajectory1.mat", "x", "y", "z","n")
N = 71;
M = length(n);
err = zeros(N);
for i = 1:N
    [ xat ] = aprox_tryg(i,n,x);  % approximation 'x'.
    [ yat ] = aprox_tryg(i,n,y);  % approximation 'y'.
    [ zat ] = aprox_tryg(i,n,z);  % approximation 'z'.
    errtx = (sqrt(sum((x - xat') .^ 2))) / M;
    errty = (sqrt(sum((y - yat') .^ 2))) / M;
    errtz = (sqrt(sum((z - zat') .^ 2))) / M;
    err(i) = errtx + errty + errtz;
end
figure(5);
plot(err);
saveas(gcf,'188941_Oskar_task6','png')

