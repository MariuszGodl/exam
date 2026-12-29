function [value] = montecarlo(fun, a, b, N)
value = 0;
N1 = 0;
M = 1.4 * max(fun(linspace(a, b)));
S = M * (b - a);
for i = 1:N
    x_val = rand(1) * (b - a) + a;
    y_val = rand(1) * M;
    fx = fun(x_val);
    if y_val < fx
        N1 = N1 + 1;
    end
    value = (N1 / N) .* S;
end
end