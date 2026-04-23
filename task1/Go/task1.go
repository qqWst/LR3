package main

import (
	"fmt"
	"math"
)

func roundTo2(x float64) float64 {
	return math.Round(x*100) / 100
}

func lhsRound(x float64) float64 {
	return roundTo2(math.Sqrt(1 - math.Pow(x+6, 2)))
}

func rhsRound(x float64) float64 {
	return roundTo2(math.Sqrt(1-math.Pow(x-6, 2)) + 1)
}

func lhsStraight(x float64) float64 {
	return roundTo2((-4.0/3.0)*x - 7)
}

func rhsStraight(x float64) float64 {
	return x - 4
}

func module(x float64) float64 {
	return -math.Abs(x) + 1
}

func graph(x float64) float64 {
	switch {
	case x <= -6:
		return lhsRound(x)
	case x <= -3:
		return lhsStraight(x)
	case x <= 2:
		return module(x)
	case x <= 6:
		return rhsStraight(x)
	default:
		return rhsRound(x)
	}
}

func calculation(x1, x2, dx float64) {
	var X, Y []float64
	for x := x1; x < x2; x += dx {
		X = append(X, x)
		Y = append(Y, graph(x))
	}
	X = append(X, x2)
	Y = append(Y, graph(x2))

	fmt.Printf("%4s %8s %8s\n", "step", "X", "Y")
	for i := 0; i < len(X); i++ {
		fmt.Printf("%4d %8.2f %8.2f\n", i+1, X[i], Y[i])
	}
}

func isValid(x float64) bool {
	return x >= -7 && x <= 7
}

func main() {
	var x1, x2, dx float64

	fmt.Print("Enter x1 [-7; 7]: ")
	fmt.Scan(&x1)
	fmt.Print("Enter x2 [x1; 7]: ")
	fmt.Scan(&x2)
	fmt.Print("Enter dx [0.1; 2]: ")
	fmt.Scan(&dx)

	if !isValid(x1) || !isValid(x2) {
		fmt.Println("x1 or x2 are incorrect!!!")
		return
	}
	if dx < 0.1 || dx > 2 {
		fmt.Println("dx is invalid!!!")
		return
	}
	if x2 < x1 {
		fmt.Println("x2 must be greater than or equal to x1")
		return
	}

	calculation(x1, x2, dx)
}
