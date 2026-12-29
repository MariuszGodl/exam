last1 = 999
beg = 2 
numL = [2..last1]

removeItem _ [] = []
removeItem a (x:b) = if x `rem` a == 1 then x:removeItem a b else removeItem a b 

