setDiff [] b = []
setDiff (c:a) b = if c `elem` b then setDiff a b else c:(setDiff a b)


