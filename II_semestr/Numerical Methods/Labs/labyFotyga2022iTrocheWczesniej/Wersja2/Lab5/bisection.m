function [xvect, fx, dx, it_cnt] = bisection(x0,x1,eps,fun)
it_cnt = [];
xvect = [];
dx = [];
fx = feval(fun ,x1);
for i = 1:1000
    err = abs(x0 - x1);
    if (err <= eps)
        break;
    end
    x2 = ((x0 + x1)/2);
    if feval(fun, x0)*feval(fun, x2)<0 
        x1 = x2;
    else
        x0 = x2;          
    end
    x2 = (x0 + x1)/2;
    err = abs(x2 - x1); 
    fx=feval(fun,x2);
    dx = [dx; err];
    xvect = [xvect; x2];
    it_cnt = [it_cnt; i];
end
end


