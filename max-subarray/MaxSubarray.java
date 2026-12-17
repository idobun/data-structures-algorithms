import java.util.Arrays;
import java.util.Random;

/**
 * Maximum Subarray Problem: Divide & Conquer vs. Kadane's Algorithm.
 *
 * Implements and benchmarks two approaches:
 * 1. Divide and Conquer: O(n log n) time, O(log n) auxiliary stack space.
 * 2. Kadane's Algorithm: O(n) time, O(1) auxiliary space.
 *
 * Both methods return the maximum sum along with the 0-based inclusive
 * start and end indices of the optimal subarray.
 */
public class MaxSubarray {

    public record SubarrayResult(long maxSum, int startIndex, int endIndex) {
        public String format(int[] arr) {
            int[] subarray = Arrays.copyOfRange(arr, startIndex, endIndex + 1);
            return String.format("Sum=%d, Indices=[%d, %d], Subarray=%s",
                    maxSum, startIndex, endIndex, Arrays.toString(subarray));
        }
    }

    // -------------------------------------------------------------------------
    // 1. Divide and Conquer — O(n log n)
    // -------------------------------------------------------------------------

    public static SubarrayResult divideAndConquer(int[] arr) {
        if (arr == null || arr.length == 0) {
            throw new IllegalArgumentException("Input array must not be null or empty.");
        }
        return divideAndConquer(arr, 0, arr.length - 1);
    }

    private static SubarrayResult divideAndConquer(int[] arr, int left, int right) {
        if (left == right) {
            return new SubarrayResult(arr[left], left, right);
        }

        int mid = left + (right - left) / 2;

        SubarrayResult leftBest = divideAndConquer(arr, left, mid);
        SubarrayResult rightBest = divideAndConquer(arr, mid + 1, right);
        SubarrayResult crossBest = maxCrossing(arr, left, mid, right);

        if (leftBest.maxSum >= rightBest.maxSum && leftBest.maxSum >= crossBest.maxSum) {
            return leftBest;
        } else if (rightBest.maxSum >= leftBest.maxSum && rightBest.maxSum >= crossBest.maxSum) {
            return rightBest;
        }
        return crossBest;
    }

    private static SubarrayResult maxCrossing(int[] arr, int left, int mid, int right) {
        long leftSum = Long.MIN_VALUE;
        long sum = 0;
        int maxLeft = mid;

        for (int i = mid; i >= left; i--) {
            sum += arr[i];
            if (sum > leftSum) {
                leftSum = sum;
                maxLeft = i;
            }
        }

        long rightSum = Long.MIN_VALUE;
        sum = 0;
        int maxRight = mid + 1;

        for (int j = mid + 1; j <= right; j++) {
            sum += arr[j];
            if (sum > rightSum) {
                rightSum = sum;
                maxRight = j;
            }
        }

        return new SubarrayResult(leftSum + rightSum, maxLeft, maxRight);
    }

    // -------------------------------------------------------------------------
    // 2. Kadane's Algorithm (Iterative) — O(n)
    // -------------------------------------------------------------------------

    public static SubarrayResult kadane(int[] arr) {
        if (arr == null || arr.length == 0) {
            throw new IllegalArgumentException("Input array must not be null or empty.");
        }

        long maxSum = arr[0];
        long currentSum = arr[0];
        int start = 0;
        int end = 0;
        int tempStart = 0;

        for (int i = 1; i < arr.length; i++) {
            if (currentSum < 0) {
                currentSum = arr[i];
                tempStart = i;
            } else {
                currentSum += arr[i];
            }

            if (currentSum > maxSum) {
                maxSum = currentSum;
                start = tempStart;
                end = i;
            }
        }

        return new SubarrayResult(maxSum, start, end);
    }

    // -------------------------------------------------------------------------
    // Edge Cases & Empirical Benchmark
    // -------------------------------------------------------------------------

    private static void runEdgeCases() {
        System.out.println("=== Edge Cases ===");
        int[][] cases = {
            {-8, -3, -6, -2, -5, -4},             // All negative
            {1, 2, 3, 4, 5},                      // All positive
            {0, 0, 0, 0},                         // All zeros
            {-42},                                // Single negative element
            {15},                                 // Single positive element
            {2, -1, 1, -5, 2, -5, 1, 1},          // Multiple optimal subarrays
            {-2, 1, -3, 4, -1, 2, 1, -5, 4}       // Standard mixed
        };

        for (int[] test : cases) {
            SubarrayResult dc = divideAndConquer(test);
            SubarrayResult kd = kadane(test);
            System.out.println("Input: " + Arrays.toString(test));
            System.out.println("  D&C    -> " + dc.format(test));
            System.out.println("  Kadane -> " + kd.format(test));
        }
        System.out.println();
    }

    private static void runBenchmarks() {
        System.out.println("=== Empirical Benchmark (10 random arrays per size, range [-100, 100]) ===");
        int[] sizes = {100, 1_000, 10_000, 100_000};
        int trials = 10;
        Random rng = new Random(42);

        System.out.printf("%-12s %-20s %-20s %-10s%n", "n", "D&C Avg (us)", "Kadane Avg (us)", "Speedup");
        System.out.println("-".repeat(65));

        for (int n : sizes) {
            double totalDcNs = 0;
            double totalKdNs = 0;

            for (int t = 0; t < trials; t++) {
                int[] arr = new int[n];
                for (int i = 0; i < n; i++) {
                    arr[i] = rng.nextInt(201) - 100;
                }

                long startDc = System.nanoTime();
                SubarrayResult resDc = divideAndConquer(arr);
                totalDcNs += (System.nanoTime() - startDc);

                long startKd = System.nanoTime();
                SubarrayResult resKd = kadane(arr);
                totalKdNs += (System.nanoTime() - startKd);

                if (resDc.maxSum != resKd.maxSum) {
                    throw new AssertionError("Mismatch between algorithms!");
                }
            }

            double avgDcUs = (totalDcNs / trials) / 1_000.0;
            double avgKdUs = (totalKdNs / trials) / 1_000.0;
            double speedup = avgKdUs > 0 ? avgDcUs / avgKdUs : 0;

            System.out.printf("%-12d %-20.2f %-20.2f %.2fx%n", n, avgDcUs, avgKdUs, speedup);
        }
    }

    public static void main(String[] args) {
        runEdgeCases();
        runBenchmarks();
    }
}
