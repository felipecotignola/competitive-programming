# Sliding Window Technique

## 1. Introduction

Sliding Window is an algorithmic technique used to solve problems involving **contiguous portions of arrays or strings**.

A window represents a continuous range of elements, usually controlled by two pointers:

- `left`: the beginning of the window.
- `right`: the end of the window.

Instead of repeatedly processing every possible subarray or substring from scratch, we maintain a current window and update it as we move through the input.

The central idea is:

**Reuse information from the previous window instead of recalculating everything.**

This technique can transform inefficient solutions into linear-time solutions.

## 2. Why Do We Need Sliding Window?

Consider the problem of finding the maximum sum of a subarray containing exactly three consecutive elements.

```text
nums = [2, 1, 5, 1, 3, 2]
```

A straightforward solution would calculate every possible group of three elements independently:

```text
2 + 1 + 5 = 8
1 + 5 + 1 = 7
5 + 1 + 3 = 9
1 + 3 + 2 = 6
```

However, notice that consecutive windows overlap.

The first window is:

```text
[2, 1, 5]
```

The second window is:

```text
   [1, 5, 1]
```

Only two elements changed:

- `2` left the window.
- `1` entered the window.

Therefore, instead of recalculating the entire sum, we can update the previous result:

```text
newSum = previousSum - outgoingElement + incomingElement
```

This is the fundamental optimization behind Sliding Window.

## 3. Fixed-Size Sliding Window

A fixed-size window always contains the same number of elements.

Typical problems include:

- Maximum sum of a subarray of size `k`.
- Minimum average of a group of `k` consecutive elements.
- Counting occurrences within fixed-length substrings.

The general process is:

1. Build the initial window.
2. Calculate the required information.
3. Move the right pointer forward.
4. Remove the element that leaves the window.
5. Add the new element.
6. Update the answer.

### Example Implementation

```c
int maxSum(int* nums, int numsSize, int k) {
    int sum = 0;

    for (int i = 0; i < k; i++) {
        sum += nums[i];
    }

    int max = sum;

    for (int right = k; right < numsSize; right++) {
        sum -= nums[right - k];
        sum += nums[right];

        if (sum > max) {
            max = sum;
        }
    }

    return max;
}
```

The window always contains exactly `k` elements.

Each movement removes one element and adds another.

## 4. Variable-Size Sliding Window

Unlike the fixed-size version, a variable-size window can grow or shrink depending on a condition.

Typical problems include:

- Longest substring without repeating characters.
- Smallest subarray whose sum is at least a target.
- Longest subarray satisfying a constraint.
- Finding the longest range containing at most `k` distinct elements.

The general process is:

1. Expand the window by moving `right`.
2. Add the new element to the information maintained by the window.
3. Check whether the window satisfies the required condition.
4. If necessary, move `left` forward to shrink the window.
5. Update the answer using the current valid window.

General structure:

```c
int left = 0;

for (int right = 0; right < n; right++) {

    // Add the new element.

    while (/* window violates the condition */) {

        // Remove the leftmost element.

        left++;
    }

    // Update the answer using the current window.
}
```

The exact implementation depends on the information that needs to be maintained.

A window may maintain:

- A running sum.
- A frequency array.
- A hash table.
- The number of distinct elements.
- The number of occurrences of a character.

The two pointers define the range, while the auxiliary information allows us to evaluate it efficiently.

## 5. Understanding Expansion and Shrinking

This is one of the most important aspects of Sliding Window.

Expanding the window means including another element by moving `right`.

Shrinking the window means removing elements from the beginning by moving `left`.

But when should we shrink it?

The answer depends on the problem's condition.

Consider finding the smallest subarray whose sum is at least a target, assuming all elements are nonnegative.

Whenever the current sum reaches the target, the window is valid.

We can then attempt to remove elements from the left to make the window smaller while preserving validity.

If removing an element makes the sum smaller than the target, the window is no longer valid.

We stop shrinking and continue expanding.

Why does this work?

Because all elements are nonnegative, removing an element cannot increase the sum.

This predictable behavior allows us to adjust the window without checking every possible subarray.

### An Important Limitation

The same strategy does not automatically work with negative numbers.

Removing a negative number can increase the sum, meaning the window's behavior is no longer predictable in the same way.

This is why the usual variable-size Sliding Window solution for minimum subarray sum is not generally correct when negative values are allowed.

The technique requires more than two pointers: it requires a condition that allows the window to be adjusted correctly.

## 6. How to Recognize Sliding Window Problems

Look for the following characteristics:

1. The problem involves a contiguous subarray or substring.
2. We need to calculate something about a continuous range.
3. A brute-force solution repeatedly processes overlapping ranges.
4. We can update the current information when elements enter or leave the window.
5. For variable-size windows, the validity condition supports a correct shrinking strategy.

A useful question is:

**If I already know the information about the current window, can I obtain the information about the next window through small updates instead of recalculating everything?**

If so, Sliding Window may be applicable.

However, not every subarray problem can be solved using this technique.

Some problems require prefix sums, binary search, monotonic queues, dynamic programming, or other approaches.

## 7. Common Mistakes

### 7.1. Confusing Contiguous and Non-contiguous Elements

Sliding Window operates on contiguous ranges.

For example:

```text
[2, 4, 6]
```

is a contiguous subarray of:

```text
[1, 2, 4, 6, 8]
```

But:

```text
[2, 6, 8]
```

is not contiguous.

Problems involving arbitrary subsequences do not automatically qualify for Sliding Window.

### 7.2. Shrinking Without a Valid Reason

Moving `left` forward must be justified by the problem's condition.

If shrinking can discard a range that might contain the optimal answer, the algorithm is incorrect.

### 7.3. Recalculating Everything

If the algorithm recalculates the entire window after every movement, it may lose the main performance benefit of the technique.

The goal is to maintain useful information incrementally.

### 7.4. Assuming Every Variable-Size Window Is Linear

The typical two-pointer pattern is O(n) when each pointer moves forward at most `n` times and the work per movement is constant or amortized constant.

If each movement triggers expensive operations, the total complexity may be higher.

## 8. Complexity Analysis

For the typical two-pointer implementation:

- **Time Complexity:** O(n), because each pointer moves forward at most `n` times.
- **Space Complexity:** Depends on the auxiliary structure.

Examples:

- Running sum only: O(1).
- Fixed-size frequency array: O(1) if the alphabet is fixed.
- Hash table storing distinct elements: up to O(n).

## 9. Final Takeaways

Sliding Window is useful when working with contiguous ranges and when the information about one window can be reused to process another.

The most important concepts are:

- A window represents a continuous range.
- `left` controls the beginning of the range.
- `right` controls its expansion.
- Fixed-size windows maintain a constant length.
- Variable-size windows expand and shrink according to a condition.
- The correctness of shrinking depends on the properties of the problem.

The key to recognizing this technique is identifying overlapping ranges and determining whether their information can be updated efficiently.
