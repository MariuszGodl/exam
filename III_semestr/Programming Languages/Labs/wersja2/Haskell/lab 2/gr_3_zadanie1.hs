exist _ [] = "No"
exist x (y:ys) = if x == y then "Yes" else exist x ys
