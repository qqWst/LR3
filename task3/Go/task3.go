package main

import "fmt"

func powInt(base int64, exp int) int64 {
	result := int64(1)
	for i := 0; i < exp; i++ {
		result *= base
	}
	return result
}

func gcd(a, b int64) int64 {
	for b != 0 {
		a, b = b, a%b
	}
	return a
}

func main() {
	var E [11][11]int64
	E[1][0] = 1
	for n := 2; n <= 10; n++ {
		E[n][0] = 1
		E[n][n-1] = 1
		for k := 1; k < n-1; k++ {
			E[n][k] = int64(n-k)*E[n-1][k-1] + int64(k+1)*E[n-1][k]
		}
	}

	var a, b int
	fmt.Scan(&a, &b)

	if b == 1 {
		fmt.Println("infinity")
		return
	}

	var N int64 = 0
	for k := 0; k < a; k++ {
		N += E[a][k] * powInt(int64(b), a-k)
	}

	D := powInt(int64(b-1), a+1)

	g := gcd(N, D)
	N /= g
	D /= g

	fmt.Printf("%d/%d\n", N, D)
}
