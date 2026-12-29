revL [] = []
revL (a:as) = revL as ++ [a]
main :: IO ()
main = do let a = [2..999] 
          print (revL a)
