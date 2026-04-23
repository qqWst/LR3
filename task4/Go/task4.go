package main

import (
	"fmt"
	"math"
)

func play(n, m int, a []int64) int {
	pref := make([]int64, n+1)
	for i := 0; i < n; i++ {
		pref[i+1] = pref[i] + a[i]
	}

	start := 0
	lastTaken := 0
	var scorePavel, scoreVika int64
	pavelTurn := true

	for start < n {
		remaining := n - start
		maxK := m
		if remaining < maxK {
			maxK = remaining
		}
		bestSum := int64(math.MinInt64)
		bestK := -1

		for k := 1; k <= maxK; k++ {
			if k == lastTaken {
				continue
			}
			sum := pref[start+k] - pref[start]
			if sum > bestSum || (sum == bestSum && k < bestK) {
				bestSum = sum
				bestK = k
			}
		}

		if bestK == -1 {
			bestK = 1
			bestSum = pref[start+1] - pref[start]
		}

		if pavelTurn {
			scorePavel += bestSum
		} else {
			scoreVika += bestSum
		}
		start += bestK
		lastTaken = bestK
		pavelTurn = !pavelTurn
	}

	if scorePavel > scoreVika {
		return 1
	}
	return 0
}

func main() {
	var n, m int
	fmt.Scan(&n, &m)
	a := make([]int64, n)
	for i := 0; i < n; i++ {
		fmt.Scan(&a[i])
	}
	fmt.Println(play(n, m, a))
}
