#!/usr/bin/env python
import random
import array
# python isn't inclusive (apparently so).
# num = random.randint(11,99)

# index starts (0)

# digits = []
# for in range (11,100) repeat 88 times -> 0 = 11 100 = 99
for num in range(11,100): 
    digits.append(num)
    random.shuffle(digits)
    for digit in digits:
        last_digit = digit % 10
    
        match last_digit:
            case 1:
                print(f"{digit} × {(digit-1) + 9}")
