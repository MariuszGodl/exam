clear;

f=1; %false
t=2; %true

pDNW(t,t,t) = 0.50;
pDNW(t,f,t) =0.30;
pDNW(t,t,f) =0.10;
pDNW(t,f,f) =0.05;
pDNW(f,t,t) =1-pDNW(t,t,t);
pDNW(f,f,t) =1-pDNW(t,f,t);
pDNW(f,t,f) =1-pDNW(t,t,f);
pDNW(f,f,f) =1-pDNW(t,f,f);

pBW(t,t) =0.50;
pBW(t,f) =0;
pBW(f,t) =1-pBW(t,t);
pBW(f,f) =1-pBW(t,f);

pZDB(t,t,t) = 0.90;
pZDB(t,f,t) =0.80;
pZDB(t,t,f) =0.10;
pZDB(t,f,f) =0.02;
pZDB(f,t,t) =1-pZDB(t,t,t);
pZDB(f,f,t) =1-pZDB(t,f,t);
pZDB(f,t,f) =1-pZDB(t,t,f);
pZDB(f,f,f) =1-pZDB(t,f,f);

pN(t)=0.30; 
pN(f)=1-pN(t);

pW(t)=0.50; 
pW(f)=1-pW(t);


% 1. Joint probability of all events (getting a 5D array)

for z = 1:2 
    for d = 1:2
        for b = 1:2
            for n = 1:2
                for w = 1:2
                    P_All(z,d,b,w,n) = pZDB(z,d,b) * pBW(b,w) * pDNW(d,n,w) * pW(w) * pN(n);
                end
            end
        end
    end
end

% 2. Checking if the sum of all probabilities is equal to 1. If it is not
% is bwoken
if sum(sum(sum(sum(sum(P_All))))) == 1
    disp('Correct input');
else
    disp('Incorrect input!');
    disp(sum(sum(sum(sum(sum(P_All))))));
end
%% 

% 3. Analitycal method 
% Getting the accurate value of P(Z|D)
% Both Z and D are true
pZD = 0;
for b = 1:2
    for n = 1:2
        for w = 1:2
            pZD = pZD + P_All(2,2,b,w,n);
        end
    end
end

% Only D is true
pD = 0;
for z = 1:2 
    for b = 1:2
        for n = 1:2
            for w = 1:2
                pD = pD + P_All(z,2,b,w,n);
            end
        end
    end
end
% conditional probability P(Z|D)
pZ_if_D = pZD/pD;
%% 

% 4.Getting probabilities by Monte Carlo method

hold on
k = 10000; % number of loops

for i=1:1500
    plot([1 1500], [pZ_if_D pZ_if_D]); % getting the analytical result on the plot

    % getting the vector of probabilities of basic events
    n = rand(1,k) < pN(2);
    w = rand(1,k) < pW(2);

    %the same but for D
    dnw = rand(1,k) < pDNW(2,2,2); % all true
    dnotnw = rand(1,k) < pDNW(2,1,2); % d,w true; n false
    dnnotw = rand(1,k) < pDNW(2,2,1); % d,n true; w false
    dnotnnotw = rand(1,k) < pDNW(2,1,1); % d true; n,w false
    %Bayes equation
    d = (dnw&n&w)|(dnotnw&~n&w)|(dnnotw&n&~w)|(dnotnnotw&~n&~w); 
    

    %the same but for B
    bw = rand(1,k) < pBW(2,2);
    bnotw = rand(1,k) < pBW(2,1);
    b = (bw&w)|(bnotw&~w);

    %the same but for Z
    zdb = rand(1,k) < pZDB(2,2,2);
    znotdb = rand(1,k) < pZDB(2,1,2);
    zdnotb = rand(1,k) < pZDB(2,2,1);
    znotdnotb = rand(1,k) < pZDB(2,1,1);
    z = (zdb&d&b)|(znotdb&~d&b)|(zdnotb&d&~b)|(znotdnotb&~d&~b); 

    
    %Probability
    P = sum(z&d)/sum(d);
    disp(i);
    if i == 1
        mean(i) = P;
    else
        mean(i) = mean(i-1) + (P - mean(i-1))/i;
    end
end
plot(1:1500, mean); %Monte Carlo










