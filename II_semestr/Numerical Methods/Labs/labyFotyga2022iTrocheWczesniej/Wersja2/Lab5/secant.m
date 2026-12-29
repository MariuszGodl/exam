function [xvect, fx, dx, it_cnt] = secant(x0,x1,eps,fun)
it_cnt = [];
xvect = [];
dx = [];
for i = 1:1000
    err = abs(x0 - x1);
    if (err <= eps)
        break;
    end
    x2 = (x0*feval(fun,x1) - x1*feval(fun,x0)) / (feval(fun,x1) - feval(fun,x0));
    x0=x1;        
    x1=x2;
    err = abs(x0 -x1);
    fx = feval(fun,x2);
    dx = [dx; err];
    xvect = [xvect; x2];
    it_cnt = [it_cnt; i];
    
end
end