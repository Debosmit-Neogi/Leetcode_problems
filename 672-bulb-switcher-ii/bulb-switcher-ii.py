class Solution:
    def flipLights(self, n: int, presses: int) -> int:
        if presses == 0:
            return 1              # nothing changes
        if n == 1:
            return 2              # on or off
        if n == 2:
            return 3 if presses == 1 else 4
        # n >= 3
        if presses == 1:
            return 4
        if presses == 2:
            return 7
        return 8