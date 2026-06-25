def is_prime(n):
    for i in range(2, int(n ** 0.5) + 1):
        if n % i == 0:
            print("Not prime")

is_prime()