function[p] = midpoint(f,a,b,n)
delta=(b-a)/n;
x=linspace(a,b,n+1);
p=0;
for i=1:n
    if (i == 1) 
        x(1) = a;
    else 
        x(i) = x(i-1) + delta;
    end
    
    m = (x(i)  + x(i+1))/2;
    p = p + delta.*f(m);
end
end
