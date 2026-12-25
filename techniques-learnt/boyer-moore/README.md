# Boyer-Moore Majority Vote Algorithm

## 1. Introduction

The Boyer-Moore Majority Vote Algorithm is an efficient technique for finding the **majority element** in an array.

A majority element is a value that appears more than half the time.

For an array of size `n`, an element `m` is a majority element if:

\[
f(m) > \frac{n}{2}
\]

Example:

```text
nums = [2, 2, 1, 1, 1, 2, 2]
```

The number `2` appears four times in an array of seven elements.

Since:

\[
4 > \frac{7}{2}
\]

`2` is the majority element.

The interesting part is that we can find this element using only two variables and a single traversal of the array.

## 2. The Core Idea: Pairwise Cancellation

The algorithm is based on a simple mathematical observation:

**A majority element appears more frequently than all other elements combined.**

Suppose we repeatedly remove two elements with different values from an array.

Consider:

```text
[2, 2, 1, 1, 1, 2, 2]
```

We can pair different values:

```text
(2, 1)
(2, 1)
(1, 2)
```

After eliminating these pairs, we have:

```text
[2]
```

The majority element survives.

But why?

Let:

- `M` be the number of occurrences of the majority element.
- `N - M` be the number of occurrences of all other elements combined.

Since the majority element appears more than half the time:

\[
M > \frac{N}{2}
\]

Rearranging:

\[
M > N - M
\]

Therefore, there are fewer non-majority elements than majority elements.

Even if every non-majority element is paired with a majority element, some majority occurrences must remain.

This is the mathematical foundation of Boyer-Moore.

## 3. Simulating Cancellation With a Counter

Instead of explicitly removing elements, Boyer-Moore simulates pairwise cancellation using two variables:

- `candidate`: the current potential majority element.
- `count`: the current balance of the candidate.

The algorithm follows three rules:

1. If `count` is zero, choose the current element as the new candidate.
2. If the current element equals the candidate, increment `count`.
3. Otherwise, decrement `count`.

In C:

```c
if (count == 0) {
    candidate = nums[i];
}

if (nums[i] == candidate) {
    count++;
} else {
    count--;
}
```

The counter represents the remaining balance after cancellation.

It does not represent the actual number of occurrences of the candidate in the entire array.

This distinction is essential.

## 4. Understanding the Algorithm Step by Step

Consider:

```text
nums = [2, 2, 1, 1, 1, 2, 2]
```

Initially:

```text
candidate = undefined
count = 0
```

Now process each element:

| Current element | Candidate | Count |
|---|---:|---:|
| 2 | 2 | 1 |
| 2 | 2 | 2 |
| 1 | 2 | 1 |
| 1 | 2 | 0 |
| 1 | 1 | 1 |
| 2 | 1 | 0 |
| 2 | 2 | 1 |

The final candidate is `2`.

Notice that whenever the counter reaches zero, the previous candidate has been completely canceled by different elements.

The next element becomes the new candidate.

The algorithm does not need to remember all previous elements because it maintains only the remaining candidate after cancellation.

## 5. Why Does the Algorithm Work?

The correctness of Boyer-Moore depends on the existence of a strict majority element.

Suppose the majority element appears `M` times, while all other elements together appear `N - M` times.

We know that:

\[
M > N - M
\]

Every cancellation removes two different elements:

- One occurrence of the majority element.
- One occurrence of another value.

In the worst case, every non-majority element eliminates one majority occurrence.

However, there are fewer non-majority elements than majority elements.

Therefore, they cannot eliminate all majority occurrences.

At least one majority occurrence must survive.

The algorithm's counter simulates this cancellation process, and the final candidate is therefore the majority element when one is guaranteed to exist.

## 6. Understanding the Counter

A common misunderstanding is to assume that `count` stores the actual frequency of the candidate.

It does not.

Consider:

```text
[2, 2, 1, 1, 1, 2, 2]
```

The actual frequency of `2` is four.

However, the final counter is one.

Why?

Because the counter stores the difference between the candidate occurrences and the different elements that have canceled them during the current balance.

It represents a remaining balance, not a frequency table.

This is why Boyer-Moore can operate using constant extra space.

## 7. Important Limitation: Candidate Does Not Always Mean Majority

Boyer-Moore always produces a candidate, even when no majority element exists.

Consider:

```text
nums = [1, 2, 3]
```

No element appears more than half the time.

The algorithm may still return a candidate, but that does not prove that it is a majority element.

When the problem does not guarantee that a majority exists, we must perform a second traversal to count the candidate's actual occurrences.

Then verify:

\[
f(candidate) > \frac{n}{2}
\]

There are therefore two possible situations:

- **Majority guaranteed:** The first traversal is sufficient.
- **Majority not guaranteed:** A second traversal is required to verify the candidate.

## 8. Implementation

When the problem guarantees that a majority element exists:

```c
int majorityElement(int* nums, int numsSize) {
    int candidate = 0;
    int count = 0;

    for (int i = 0; i < numsSize; i++) {

        if (count == 0) {
            candidate = nums[i];
        }

        if (nums[i] == candidate) {
            count++;
        } else {
            count--;
        }
    }

    return candidate;
}
```

If a majority element is not guaranteed, we must count the candidate's occurrences after the first traversal.

## 9. How to Recognize Boyer-Moore Problems

Look for problems involving:

- Finding an element that appears more than `n / 2` times.
- Finding a strict majority element without additional storage.
- Processing a sequence while maintaining a candidate and a cancellation balance.

Ask yourself:

**Does one value appear more frequently than all other values combined?**

If the answer is yes, pairwise cancellation may be the key to solving the problem.

However, Boyer-Moore is not a general-purpose frequency counter.

It does not directly solve:

- Finding the most frequent element when no strict majority exists.
- Finding an element that appears exactly once.
- Finding all elements with arbitrary frequency conditions.
- Finding every element that appears more than `n / 3` times using the basic two-variable version.

Some of these problems have adapted algorithms, but their logic and requirements are different.

## 10. Complexity Analysis

- **Time Complexity:** O(n), because every element is processed once. If candidate verification is required, the algorithm performs two traversals, which is still O(n).
- **Space Complexity:** O(1), because only the candidate and counter are maintained.

## 11. Final Takeaways

Boyer-Moore works by simulating the cancellation of pairs of different elements.

Its correctness comes from a fundamental property of majority elements: they appear more frequently than all other elements combined.

The most important concepts are:

- A majority element appears more than `n / 2` times.
- Different elements can be paired and canceled.
- The candidate represents the current surviving value.
- The counter represents the remaining balance, not the actual frequency.
- The majority guarantee is essential for correctness.
- Without that guarantee, the candidate must be verified.

The key to understanding Boyer-Moore is not memorizing the counter operations, but understanding why pairwise cancellation cannot eliminate a strict majority element.
