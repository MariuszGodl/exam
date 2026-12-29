function[t] = trapezoidal(f,a,b,n)
delta = (b-a)/n;
x = linspace(a,b,n+1);
t = 0;
for i=1:n
    if (i == 1) 
        x(1) = a;
    else 
        x(i) = x(i-1) + delta;
    end
    
    m = (f(x(i))  + f(x(i+1)))/2;
    t = t + delta.*m;
end
end
