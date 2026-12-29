revL [] = []
revL (h:t) = revL t ++ [h]

main = let result = revL [2..999] in putStrLn(show result)