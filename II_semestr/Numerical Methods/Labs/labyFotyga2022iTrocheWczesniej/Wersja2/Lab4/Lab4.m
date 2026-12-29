clc % clear command window
clear all % clear the workspace
close all % close figure windows

diary('diary_188941_lab3');

% Task A
% ----------------------------------
N = 10;
density = 3; 
Edges = generate_network(N, density);
% use function generate_network to create table Edges
% ----------------------------------

% Task B
% ----------------------------------
% create a function that returns tables A,B,I,b, and M (input: Edges)
% update the command below replacing 'taskB' with 'taskB_yourIndexNumber'
[A, B, I, b, M] = descript_connections(Edges);
save taskB_188941 A B I M b
% ----------------------------------

% Task C
% ----------------------------------
% write a formula for the direct solution to Mr=b (see the instruction to Lab2 for details)
% update the command below replacing 'taskC' with 'taskC_yourIndexNumber'
r = M\b;
save taskC_188941 r
% ----------------------------------

% Task D
% ----------------------------------
clc
clear all
close all

N = [500, 1000, 3000, 6000, 12000];
density = 10;

for i = 1:length(N)
    % Generate table Edges for N corresponding to the loop index
    Edges = generate_network(N(i), density);

    % Generate tables A,B,I,b, and M
    [A, B, I, b, M] = descript_connections(Edges);

    tic

    % Formula for the direct solution to Mr=b 
    r=M\b;
    
    timeDirect(i) = toc;
end

figure(1)
% plot computational time vs N (label both axes and add a title)
plot(N, timeDirect)
ylabel('Time')
xlabel('Quantity')
title('Computational time vs quantity')
saveas(gcf,'taskD_188941','png')

figure(2)
% plot computational time vs N using function semilogy (label both axes and add a title)
semilogy(N, timeDirect)
ylabel('Time')
xlabel('Quantity')
title('Computational time vs logarithmic quantity')
saveas(gcf,'taskD_semilog_188941','png')
%----------------------------------

% Repeat Task D using r = inv(M)*b instead of r = M\b. 
% To this end, consider only 4 cases: N = [500,1000,3000,6000]

% clc
% clear all
% close all
% 
% N = [500, 1000, 3000, 6000];
% density = 10;
% 
% for i = 1:length(N)
%     % Generate table Edges for N corresponding to the loop index
%     Edges = generate_network(N(i), density);
% 
%     % Generate tables A,B,I,b, and M
%     [A, B, I, b, M] = descript_connections(Edges);
% 
%     tic
% 
%     % Formula for the direct solution to Mr=b 
%     r = inv(M)*b;
%     
%     timeDirect(i) = toc;
% end
% 
% figure(1)
% % plot computational time vs N (label both axes and add a title)
% plot(N, timeDirect)
% ylabel('Time')
% xlabel('Quantity')
% title('Computational time vs quantity : slow version')
% saveas(gcf,'taskD_188941_slow','png')

% Task E
% Jacobi
%----------------------------------
clc
clear all
close all

N = [500, 1000, 3000, 6000, 12000];
density=10;
eps=10^-10;
iterMax=10^3;

for i=1:1:length(N)
    % Generate Edges
    Edges = generate_network(N(i), density);

    % Generate tables A,B,I,b,M
    [A, B, I, b, M] = descript_connections(Edges);

    % Generate the lower triangular part of matrix M using L=tril(M,-1);
    % Generate the upper triangular part of matrix M using U=triu(M,1);
    % Generate the the main diagonal of matrix M using D=diag(diag(M));
    L=tril(M,-1);
    U=triu(M,1);
    D=diag(diag(M));

    % Set the initial r vector using ones(N(i),1);
    r = ones(N(i), 1);

    tic

    fprintf('Executing Jacobi method for N=%i:\n',N(i));

    % Implement iterative Jacobi method here using 'j' and its index
    % Use parameter 'iterMax' to fix the maximum number of iterations    
    % Use the forward substitution instead of using explicit matrix inverse
   
    for j = 1:1:iterMax
        r = -D\(L+U) * r + (D)\b;

        % Calculate residuum vector 'res' and its norm 'nres'
        res = M * r - b;
        nres(j) = norm(res);

        disp(nres(j)) % displays the current norm of 'res'
    
        if nres(j)<=eps % stop condition
            timeJacobi(i)=toc;
            iter(i)=j;
            nresAll(i)=nres(j);
            fprintf('Number of iterations for N=%i: %i\n',N(i),iter(i));
            break
        end
    end
end

figure(1)
% plot computational time (timeJacobi) vs N (label both axes and add a title) 
% update the command below replacing 'taskE1' with 'taskE1_yourIndexNumber'
plot(N, timeJacobi)
ylabel('Time')
xlabel('Quantity')
title('Computational time vs quantity : Jacobi method')
saveas(gcf,'taskE1_188941','png')

figure(2)
% plot number of iterations (iter) vs N (label both axes and add a title) 
% update the command below replacing 'taskE2' with 'taskE2_yourIndexNumber'
plot(N, iter)
ylabel('Number of iterations')
xlabel('Quantity')
title('Number of iterations vs quantity : Jacobi method')
saveas(gcf,'taskE2_188941','png')

figure(3)
% plot residdum vector norm (nresAll) vs N using function semilogy (label both axes and add a title) 
% update the command below replacing 'taskE3' with 'taskE3_yourIndexNumber'
semilogy(N, nresAll)
ylabel('Residdum norm')
xlabel('Quantity')
title('Relative error : Jacobi method')
saveas(gcf,'taskE3_188941','png')
save taskE timeJacobi iter nresAll
% ----------------------------------

% Task F
% ----------------------------------
clc
clear all
close all
% Do the same as in Task G, but for Gauss-Seidel method

% Gauss-Seidel

N = [500, 1000, 3000, 6000, 12000];
density=10;
eps=10^-10;
iterMax=10^3;
for i=1:1:length(N)
    % Generate Edges
    Edges = generate_network(N(i), density);

    % Generate tables A,B,I,b,M
    [A, B, I, b, M] = descript_connections(Edges);

    % Generate the lower triangular part of matrix M using L=tril(M,-1);
    % Generate the upper triangular part of matrix M using U=triu(M,1);
    % Generate the the main diagonal of matrix M using D=diag(diag(M));
    L=tril(M,-1);
    U=triu(M,1);
    D=diag(diag(M));

    % Set the initial rGS vector using ones(N(i),1);
    rGS = ones(N(i), 1);

    tic

    fprintf('Executing Gauss-Seidel method for N=%i:\n',N(i));

    % Implement iterative Gauss-Seidel method here using 'j' and its index
    % Use parameter 'iterMax' to fix the maximum number of iterations    
    % Use the forward substitution instead of using explicit matrix inverse
   % use variables: rGS, res, nres, timeGS, iter, nresAll
    for j = 1:1:iterMax
        rGS = - (D + L) \ (U * rGS) + (D + L)\b;

        % Calculate residuum vector 'res' and its norm 'nres'
        res = M * rGS - b;
        nres(j) = norm(res);

        disp(nres(j)) % displays the current norm of 'res'
    
        if nres(j)<=eps % stop condition
            timeGS(i)=toc;
            iter(i)=j;
            nresAll(i)=nres(j);
            fprintf('Number of iterations for N=%i: %i\n',N(i),iter(i));
            break
        end
    end
end

figure(1)
% plot computational time (timeGS) vs N (label both axes and add a title) 
% update the command below replacing 'taskE1' with 'taskE1_yourIndexNumber'
plot(N, timeGS)
ylabel('Time')
xlabel('Quantity')
title('Computational time vs quantity : Gauss-Seidel method')
saveas(gcf,'taskF1_188941','png')

figure(2)
% plot number of iterations (iter) vs N (label both axes and add a title) 
% update the command below replacing 'taskE2' with 'taskE2_yourIndexNumber'
plot(N, iter)
ylabel('Number of iterations')
xlabel('Quantity')
title('Number of iterations vs quantity : Gauss-Seidel method')
saveas(gcf,'taskF2_188941','png')

figure(3)
% plot residdum vector norm (nresAll) vs N using function semilogy (label both axes and add a title) 
% update the command below replacing 'taskE3' with 'taskE3_yourIndexNumber'
semilogy(N, nresAll)
ylabel('Residdum norm')
xlabel('Quantity')
title('Relative error : Gauss-Seidel method')
saveas(gcf,'taskF3_188941','png')
save taskF timeGS iter nresAll


% ----------------------------------
diary off