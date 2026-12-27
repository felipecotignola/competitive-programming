# Kadane's Algorithm

## 1. Problem Definition

Kadane's Algorithm solves the **Maximum Subarray Problem**.

Given an integer array `nums`, find a contiguous subarray with the largest possible sum and return that sum.

A subarray must contain at least one element, and its elements must occupy consecutive positions in the original array.

**Example:**

```text
Input:  [-2, 1, -3, 4, -1, 2, 1, -5, 4]
Output: 6
```

The maximum-sum subarray is:

```text
[4, -1, 2, 1]

4 + (-1) + 2 + 1 = 6
```

The challenge is finding this subarray efficiently without evaluating every possible combination of boundaries.

## 2. Understanding the Problem

A straightforward approach would be to consider every possible starting and ending position, calculate the sum of each subarray, and keep track of the maximum.

However, this introduces unnecessary work.

Consider the following situation:

```text
[-2, 1, -3, 4, -1, 2, 1]
```

Suppose we are currently considering a subarray that starts at the first element:

```text
[-2, 1, -3, 4]
```

Its sum is:

```text
-2 + 1 - 3 + 4 = 0
```

Would including the elements before `4` actually help us?

No.

The prefix `[-2, 1, -3]` contributes `-4` to the sum. Starting directly at `4` produces a larger result.

This leads to an important observation:

**A subarray with a non-positive sum is never beneficial to extend when looking for a maximum-sum subarray.**

If the accumulated sum is negative, discarding it increases the resulting sum.

If it is zero, discarding it preserves the resulting sum.

This is the central observation behind Kadane's Algorithm.

## 3. The Core Idea

Instead of evaluating every possible subarray, Kadane's Algorithm processes the array from left to right while maintaining two values:

- `currentSum`: The maximum sum of a subarray that must end at the current position.
- `maxSum`: The maximum subarray sum found anywhere in the array so far.

At each position, we have exactly two possibilities:

1. Extend the previous subarray by including the current element.
2. Discard the previous subarray and start a new one at the current element.

Mathematically:

\[
currentSum_i = \max(nums_i,\ currentSum_{i-1}+nums_i)
\]

The global maximum is updated using:

\[
maxSum_i = \max(maxSum_{i-1},\ currentSum_i)
\]

The algorithm chooses the better option at every position.

### Why does this work?

The previous accumulated sum represents the best possible contribution from a subarray ending at the previous position.

If that contribution is negative, extending the subarray makes the result worse.

If it is positive, extending the subarray is better than starting over.

Therefore, we only need to preserve a previous subarray when its contribution is beneficial.

## 4. Visualizing the Algorithm

Consider:

```text
nums = [-2, 1, -3, 4, -1, 2, 1, -5, 4]
```

Initially:

```text
currentSum = -2
maxSum     = -2
```

Now process each element.

| Index | Element | Decision | currentSum | maxSum |
|---:|---:|---|---:|---:|
| 0 | -2 | Initialize | -2 | -2 |
| 1 | 1 | Start new subarray | 1 | 1 |
| 2 | -3 | Extend | -2 | 1 |
| 3 | 4 | Start new subarray | 4 | 4 |
| 4 | -1 | Extend | 3 | 4 |
| 5 | 2 | Extend | 5 | 5 |
| 6 | 1 | Extend | 6 | 6 |
| 7 | -5 | Extend | 1 | 6 |
| 8 | 4 | Extend | 5 | 6 |

The resulting maximum is `6`.

### Understanding the decisions visually

The most important transition happens when the accumulated sum becomes negative.

Consider:

```text
[-2, 1, -3, 4]
```

After processing the first three elements:

```text
currentSum = -4
```

When we encounter `4`, we compare:

```text
Extend: -4 + 4 = 0
Restart: 4
```

We choose `4`.

The previous elements are discarded because they would only reduce the sum.

The same reasoning applies throughout the array.

## 5. Implementation in C

```c
int maxSubArray(int* nums, int numsSize) {
    int currentSum = nums[0];
    int maxSum = nums[0];

    for (int i = 1; i < numsSize; i++) {
        if (currentSum <= 0) {
            currentSum = nums[i];
        } else {
            currentSum += nums[i];
        }

        if (currentSum > maxSum) {
            maxSum = currentSum;
        }
    }

    return maxSum;
}
```

### Understanding the implementation

**Initialization**

```c
int currentSum = nums[0];
int maxSum = nums[0];
```

Both variables start with the first element.

This is important because the problem requires a non-empty subarray.

Initializing them to zero would produce an incorrect result for arrays containing only negative numbers.

**Discarding an unhelpful prefix**

```c
if (currentSum <= 0) {
    currentSum = nums[i];
}
```

If the previous accumulated sum is non-positive, there is no advantage in keeping it.

We start a new subarray at the current element.

**Extending the current subarray**

```c
else {
    currentSum += nums[i];
}
```

If the accumulated sum is positive, including the current element in the existing subarray is better than starting over.

**Updating the global maximum**

```c
if (currentSum > maxSum) {
    maxSum = currentSum;
}
```

The current subarray might be the best one encountered so far.

Notice that `currentSum` and `maxSum` have different responsibilities:

- `currentSum` describes a subarray ending at the current position.
- `maxSum` remembers the best result regardless of its ending position.

## 6. Mathematical Proof of Correctness

To prove that Kadane's Algorithm works, we need to establish that its decisions never discard a potentially optimal solution.

### 6.1. The invariant

After processing position `i`, we claim that:

1. `currentSum` is the maximum sum among all non-empty subarrays ending exactly at position `i`.
2. `maxSum` is the maximum sum among all non-empty subarrays contained within the processed prefix `nums[0...i]`.

We can prove both properties using mathematical induction.

### 6.2. Base Case

At the first position, there is only one possible non-empty subarray:

```text
[nums[0]]
```

Therefore:

```text
currentSum = nums[0]
maxSum     = nums[0]
```

Both variables are correct.

The invariant holds for the first position.

### 6.3. Inductive Step

Assume that the invariant holds at position `i - 1`.

Now consider position `i`.

Any non-empty subarray ending at position `i` must belong to one of two categories:

**Case 1: The subarray starts at position `i`.**

Its sum is:

\[
nums_i
\]

**Case 2: The subarray starts before position `i`.**

It must include the previous position and end at `i`.

Its sum is maximized by extending the maximum-sum subarray ending at `i - 1`.

By the inductive hypothesis, that previous maximum is `currentSum`.

Therefore, its sum is:

\[
currentSum_{i-1}+nums_i
\]

These are the only two possibilities.

Consequently, the maximum subarray sum ending at position `i` is:

\[
currentSum_i =
\max(nums_i,\ currentSum_{i-1}+nums_i)
\]

This is exactly the decision implemented by Kadane's Algorithm.

After calculating `currentSum`, we compare it with the previous global maximum:

\[
maxSum_i =
\max(maxSum_{i-1},\ currentSum_i)
\]

Every subarray contained in the processed prefix either:

- Was already contained in the previous prefix; or
- Ends at the current position.

Therefore, this comparison also considers every possible optimal subarray.

Both invariant properties are preserved.

### 6.4. Conclusion

By mathematical induction, the invariant holds at every position.

When the algorithm finishes processing the last element, `maxSum` represents the maximum sum among all non-empty contiguous subarrays of the original array.

Therefore, **Kadane's Algorithm is correct.**

## 7. Complexity Analysis

Let `n` represent the number of elements in the array.

| Complexity | Result | Explanation |
|---|---|---|
| Time | O(n) | Every element is processed exactly once. |
| Auxiliary Space | O(1) | Only two additional variables are maintained. |

### Best, Average and Worst Cases

All three cases have the same asymptotic complexity.

| Case | Time Complexity |
|---|---|
| Best | O(n) |
| Average | O(n) |
| Worst | O(n) |

Regardless of the distribution of positive and negative numbers, the algorithm must traverse the array once.

Its performance does not depend on the input arrangement.

## 8. Comparison with Other Approaches

The main advantage of Kadane's Algorithm becomes clearer when compared with alternative solutions.

| Approach | Time Complexity | Auxiliary Space |
|---|---:|---:|
| Brute Force (recalculating sums) | O(n³) | O(1) |
| Brute Force (running sums) | O(n²) | O(1) |
| Divide and Conquer | O(n log n) | O(log n) |
| Kadane's Algorithm | **O(n)** | **O(1)** |

The quadratic approach already eliminates redundant sum calculations by maintaining a running sum for each starting position.

Kadane's Algorithm goes further.

Instead of considering every possible starting position, it recognizes that a non-positive accumulated prefix can be discarded without losing an optimal solution.

This reduces the problem to a single traversal.

## 9. When to Recognize Kadane's Algorithm

Look for this algorithm when a problem asks you to:

- Find the maximum sum of a contiguous subarray.
- Find the minimum sum of a contiguous subarray (with an analogous transformation).
- Optimize an accumulated value over a contiguous segment.
- Find a segment where extending a previous solution can be compared against starting a new one.

The most recognizable characteristic is the decision:

**Should I extend the current subarray or discard it and start a new one?**

If this decision can be made using the optimal solution ending at the previous position, Kadane's approach may be applicable.

### Important Distinction: Kadane vs. Sliding Window

Both techniques deal with contiguous subarrays, but they solve problems using different reasoning.

**Sliding Window** generally maintains a window and adjusts its boundaries according to some condition or constraint.

**Kadane's Algorithm** maintains the best subarray ending at the current position and decides whether its accumulated contribution is worth preserving.

Kadane does not need to maintain a conventional left and right window or explicitly move a left pointer.

Its optimization comes from discarding prefixes that cannot improve the sum.

## 10. Limitations

Kadane's standard formulation solves the maximum-sum contiguous subarray problem.

It does not directly solve problems involving:

- A fixed subarray length.
- A minimum or maximum window size.
- Multiple simultaneous window constraints.
- Arbitrary non-contiguous subsequences.

These problems may require different techniques or modifications.

---

## Final Takeaway

The key to Kadane's Algorithm is recognizing that **a non-positive prefix cannot improve the sum of a subarray that extends beyond it**.

Rather than examining every possible subarray, the algorithm maintains only the best subarray ending at the current position.

This local decision is sufficient because every optimal subarray ending at the current position must either start there or extend an optimal subarray ending at the previous position.

That is what allows the Maximum Subarray Problem to be solved in:

\[
\boxed{O(n)\text{ time and }O(1)\text{ space}}
\]
