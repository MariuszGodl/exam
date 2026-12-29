function [value] = simpson(fun, a, b, n)
delta = (b - a) / n;
value = 0;
x = linspace(a, b, n+1);
for i = 1:n
    if (i == 1)
        x(1) = a;
    end
    x(i) = a + (i - 1) .* delta;
    value = value + delta .* (fun(x(i)) + 4 .* fun((x(i) + x(i+1)) / 2) + fun(x(i+1))) / 6;
end
end