function [I] = simpson(f,a,b,n)

dx=(b-a)/n;
x=linspace(a,b,n+1);
I=0;

for i=1:(length(x)-1)
I=I+ (  f(x(i)) +   4*f((  x(i+1) +  x(i) )/2)+f( x(i+1) ) );
end
%for
I=dx*(1/6)*I;
end %function
