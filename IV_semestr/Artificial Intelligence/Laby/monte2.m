i=100;
counter=0;
wasAll=0;
toPlt = zeros(12,1);
for k=1:15
    i=i*2;
    counter=0;
    wasAll=0;
    for j=1:i
        wasS = 0;
        wasU = 0;
        wasW = 0;
        W=rand < 0.007;
        B = rand <0.7;
        if W == 1
            wasW = 1;
            S=rand < 0.17;
            if S == 1 && B == 0
                wasS=1;
                Z = rand < 0.15;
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
        if wasU==1
            if wasS==1
                counter = counter+1;
                if wasW==1
                    wasAll = wasAll+1;
                end
            end
        end
    end
    toPlt(k) = (wasAll/counter)
end 
plot(toPlt)