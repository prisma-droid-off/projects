#!/usr/bin/env python
import random
import array
# python isn't inclusive (apparently so).
# num = random.randint(11,99)

# index starts (0)

# for in range (11,100) repeat 89 times -> 0 = 11 100 = 99
digits = []
for num in range(11,100): 
    digits.append(num)

shuffled_list = random.sample(digits, len(digits))

# print(f"shuffled-list: {shuffled_list}")
# print(f"original-list: {digits}")
# print(len(digits))

for digit in shuffled_list:
    last_digit = digit % 10

    match last_digit:
        case 1:
            print(f"{digit} × {(digit-1) + 9}")
        case 2:
            print(f"{digit} × {(digit-2) + 8}")
        case 3:
            print(f"{digit} × {(digit-3) + 7}")
        case 4:
            print(f"{digit} × {(digit-4) + 6}")
        case 5:
            print(f"{digit} × {(digit-5) + 5}")
        case 6:
            print(f"{digit} × {(digit-6) + 4}")
        case 7:
            print(f"{digit} × {(digit-7) + 3}")
        case 8:
            print(f"{digit} × {(digit-8) + 2}")
        case 9:
            print(f"{digit} × {(digit-9) + 1}")
