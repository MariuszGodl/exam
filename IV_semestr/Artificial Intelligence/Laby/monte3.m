i=100;
counter=0;
wasAll=0;
toPlt = zeros(12,1);
for k=1:15
    i=i*2;
    counter=0;
    wasAll=0;
    for j=1:i
        wasU = 0;
        wasG = 0;
        W=rand < 0.007;
        B = rand <0.7;
        if W == 1
            S=rand < 0.17;
            if S == 1 && B == 0
                Z = rand < 0.15;
                G = rand < 0.1;
                if G == 1
                    wasG = 1;
                end
                if Z == 1
                    U = rand < 0.1;
                    if U == 1
                        wasU=1;
                    end
                else
                    U = rand < 0.02;
                    if U == 1
                        wasU=1;
                    end
                end
            elseif S == 0 && B == 0
                Z = rand < 0.05;
                G = rand < 0.03;
                if G == 1
                    wasG = 1;
                end
                if Z == 1
                    U = rand < 0.1;
                    if U == 1
                        wasU=1;
                    end
                else
                    U = rand < 0.02;
                    if U == 1
                        wasU=1;
                    end
                end
            elseif S == 1 && B == 1
                Z = rand < 0.6;
                G = rand < 0.1;
                if G == 1
                    wasG = 1;
                end
                if Z == 1
                    U = rand < 0.1;
                    if U == 1
                        wasU=1;
                    end
                else
                    U = rand < 0.02;
                    if U == 1
                        wasU=1;
                    end
                end
            elseif S == 0 && B == 1
                Z = rand < 0.35;
                G = rand < 0.03;
                if G == 1
                    wasG = 1;
                end
                if Z == 1
                    U = rand < 0.1;
                    if U == 1
                        wasU=1;
                    end
                else
                    U = rand < 0.02;
                    if U == 1
                        wasU=1;
                    end
                end
            end
        else
            S=rand < 0.07;
            if S == 1
                wasS=1;
                Z = rand < 0.15;
                G = rand < 0.1;
                if G == 1
                    wasG = 1;
                end
                if Z == 1
                    U = rand < 0.1;
                    if U == 1
                        wasU=1;
                    end
                else
                    U = rand < 0.02;
                    if U == 1
                        wasU=1;
                    end
                end
            else
                G = rand < 0.03;
                if G == 1
                    wasG = 1;
                end
                Z = rand < 0.05;
                if Z == 1
                    U = rand < 0.1;
                    if U == 1
                        wasU=1;
                    end
                else
                    U = rand < 0.02;
                    if U == 1
                        wasU=1;
                    end
                end
            end
        end
        if wasG==1
            if wasU==1
                wasAll = wasAll+1;
            end
        end
    end
    toPlt(k) = (wasAll/i)
end 
plot(toPlt)