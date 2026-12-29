function [answ] = monte_carlo(f,a,b,n) 
c = max(density(1:n))+ 1;

x=rand(1,n);
%x=x*b; (x+a)*(b-a);
x=a+x*(b-a);
y=rand(1,n)*c;

%for i = 1:n
 % x(i) = mod(rand(), b-a)+a; %problem z losowaniem
  %y(i) = mod(rand(), c);
%end

S = (b-a)*c;
ty = f(x);
Na = 0;
for i = 1:n
  if(y(i)<ty(i))
    Na = Na + 1;
  end
end
answ = (Na/n*S)*10; %answer=aswer*10
end
