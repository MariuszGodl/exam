clc
clear all
close all

% First task
a1 = -2;
q = -4;
v = (a1*q.^[0:9]);
plot(v);

% Second task
prompt="Enter the index of the sequence: ";
n=input(prompt);
F = [1,1;1,0]^n*[1;1];
plot(F);

%Third task
[R, I] = meshgrid(-2:0.003:1, -1.5:0.003:1.5);
C = R + 1i * I;
Z = zeros(1001, 1001);
K = zeros(1001, 1001);
for k = 1:100
    for i = 1:1001
        for j = 1:1001
            Z(i, j) = Z(i, j) .^ 2 + C(i, j);
            if (abs(Z(i, j)) > 2 && K(i, j) == 0)
                K(i, j) = 100 - k;
            end
        end
    end
end

imagesc(K);
colormap hot(K);
axis square(K);

