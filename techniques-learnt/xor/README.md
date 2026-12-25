# Bitwise XOR (Exclusive OR)

## 1. Introduction

XOR (Exclusive OR) is a bitwise operator that compares two binary numbers, bit by bit.

For each pair of corresponding bits:

- If the bits are different, the result is `1`.
- If the bits are equal, the result is `0`.

In C, XOR is represented by the `^` operator.

Example:

```c
int result = 5 ^ 3;
```

Binary representation:

```text
5 = 101
3 = 011
---------
    110 = 6
```

Therefore, `5 ^ 3 = 6`.

Although XOR is a simple bitwise operation, its mathematical properties make it extremely useful for solving algorithmic problems.

## 2. Fundamental Properties

Understanding XOR requires knowing four important properties.

### 2.1. Self-cancellation

```text
a ^ a = 0
```

A number XORed with itself always produces zero.

This happens because every corresponding bit is identical, resulting in zero for every position.

Example:

```text
  1010
^ 1010
------
  0000
```

This property allows us to eliminate pairs of identical values.

### 2.2. Identity element

```text
a ^ 0 = a
```

XORing any number with zero preserves its original value.

Example:

```text
  1010
^ 0000
------
  1010
```

This is why XOR accumulators are commonly initialized with zero.

### 2.3. Commutativity

```text
a ^ b = b ^ a
```

The order of the operands does not affect the result.

This allows us to rearrange values before performing XOR operations.

### 2.4. Associativity

```text
(a ^ b) ^ c = a ^ (b ^ c)
```

The grouping of operations does not affect the result.

Together, commutativity and associativity allow us to group identical values, even when they are not adjacent in the original array.

## 3. Understanding Cancellation

Consider the following array:

```text
nums = [4, 7, 4, 9, 7]
```

Suppose we want to find the element that appears only once.

We XOR every element:

```text
result = 0 ^ 4 ^ 7 ^ 4 ^ 9 ^ 7
```

Using commutativity and associativity, we can rearrange the operations:

```text
result = (4 ^ 4) ^ (7 ^ 7) ^ 9
```

Applying self-cancellation:

```text
result = 0 ^ 0 ^ 9
```

Applying the identity property:

```text
result = 9
```

The duplicated values cancel each other out, leaving the unique value.

The important insight is that XOR does not need to know where the duplicates are located. Their positions do not matter because the operation is both commutative and associative.

## 4. When Should We Use XOR?

XOR is particularly useful when:

- Finding an element that appears once while every other element appears exactly twice.
- Finding a missing number under suitable constraints.
- Comparing collections of values where identical elements should cancel each other.
- Manipulating individual bits.
- Identifying differences between binary representations.

When analyzing a problem, ask:

**Can repeated values cancel each other out, leaving the information I need?**

If the answer is yes, XOR may be a suitable approach.

However, the problem's constraints are essential.

For example:

```text
a ^ a = 0
a ^ a ^ a = a
```

Therefore, ordinary XOR does not eliminate values that appear three times.

It is not a general-purpose frequency-counting technique.

## 5. Example: Single Number

The classic Single Number problem asks us to find the element that appears exactly once, assuming every other element appears twice.

Implementation:

```c
int singleNumber(int* nums, int numsSize) {
    int result = 0;

    for (int i = 0; i < numsSize; i++) {
        result ^= nums[i];
    }

    return result;
}
```

The accumulator stores the XOR of all processed elements.

Every duplicated value eventually cancels itself out, regardless of its position.

## 6. Mathematical Proof of Correctness

Let `u` be the unique element, and let all other elements appear in pairs.

Because XOR is associative and commutative, the entire expression can be rearranged:

\[
R = u \oplus a_1 \oplus a_1 \oplus \cdots
\oplus a_k \oplus a_k
\]

Using self-cancellation:

\[
a_i \oplus a_i = 0
\]

All duplicate pairs become zero:

\[
R = u \oplus 0 \oplus 0 \oplus \cdots
\]

Finally, using the identity property:

\[
\boxed{R = u}
\]

Therefore, the algorithm always returns the unique element under the problem's constraints.

## 7. Complexity Analysis

- **Time Complexity:** O(n), because every array element is processed exactly once.
- **Space Complexity:** O(1), because only one auxiliary variable is required.

## 8. Final Takeaways

XOR is useful because its mathematical properties allow us to eliminate repeated values without explicitly counting their occurrences.

The most important properties to remember are:

- `a ^ a = 0`
- `a ^ 0 = a`
- `a ^ b = b ^ a`
- `(a ^ b) ^ c = a ^ (b ^ c)`

The key to recognizing XOR problems is identifying whether the problem contains a structure that can be simplified through cancellation.

Instead of thinking only about individual operations, understand how these properties interact to produce the final result.
