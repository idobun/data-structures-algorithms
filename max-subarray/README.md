# Maximum Subarray Problem — Java

Comparison and implementation of two algorithms for the Maximum Subarray Problem in Java:
- **Divide and Conquer** — $\Theta(n \log n)$ time, $\Theta(\log n)$ stack space
- **Kadane's Algorithm** — $\Theta(n)$ time, $\Theta(1)$ space

Both implementations return the maximum sum along with the 0-based inclusive `[start, end]` indices of the subarray.

## Complexity

| Algorithm | Time Complexity | Auxiliary Space |
| :--- | :--- | :--- |
| Divide and Conquer | $\Theta(n \log n)$ | $\Theta(\log n)$ |
| Kadane's Algorithm | $\Theta(n)$ | $\Theta(1)$ |

**Recurrence (Divide & Conquer):**
$$T(n) = 2T(n/2) + \Theta(n) \implies T(n) = \Theta(n \log n)$$

## Run

Requires Java 16+ (uses `record`).

```bash
javac MaxSubarray.java
java MaxSubarray
```

## Included
- **`MaxSubarray.java`** — Clean implementations, edge-case validation (all-negative, all-positive, zeros, single element, multiple optimal subarrays), and randomized benchmarks for $n = 10^2, 10^3, 10^4, 10^5$.
