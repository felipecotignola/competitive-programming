/**
 * Note: The returned array must be malloced, assume caller calls free().
 */

typedef struct Hash{
    int* arr;
}Hash;

Hash* newHash(int n){
    Hash* h=malloc(sizeof(Hash));
    h->arr=malloc(n*sizeof(int));
    for(int i=0;i<n;i++){
        h->arr[i]=-1;
    }
    return h;
}

int hashFunc(int x,int n){
    int pos=x%n;
    return pos<0? pos+n : pos;
}

void insert(int* hash,int* nums,int i,int n){
    int pos=hashFunc(nums[i],n);
    while(hash[pos]!=-1){
        pos=(pos+1)%n;
    }
    hash[pos]=i;
}

int check(int* hash,int* nums,int x,int n){
    int pos=hashFunc(x,n);
    while(hash[pos]!=-1){
        if(nums[hash[pos]]==x){
            return hash[pos];
        }
        pos=(pos+1)%n;
    }
    return -1;
}


int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    int* answ=malloc(2*sizeof(int));
    *returnSize=2;
    Hash* h=newHash(numsSize);
    for(int i=0;i<numsSize;i++){
        int diff=target-nums[i];
        int j=check(h->arr,nums,diff,numsSize);
        if(j!=-1){
            answ[0]=j;
            answ[1]=i;
            free(h->arr);
            free(h);
            return answ;
        }
        insert(h->arr,nums,i,numsSize);
    }
    free(h->arr);
    free(h);
    free(answ);
    return NULL;
}

/*
## Approach

Given an array and a `target`, we need the indexes of two numbers that add up to `target`. The brute-force solution scans the whole array for each element, which takes O(n²). To avoid that, I use a **hash table** that stores the indexexes of every number seen so far, turning each linear search into an O(1) average-time lookup.

## Structure

- The table treats collisions with **linear probing** and is initialized with `-1`, which means "empty slot".
- It stores **indexes of the original array**, not the values themselves. To read the value of a slot, I use `nums[hash[pos]]`.
- Functions: `hashFunc` (computes the starting position), `insert` (inserts an index), and `check` 

## The `check` function

**Goal:** find out whether a value has already appeared in the array, without scanning it again.

**Returns:** the index of that value in the original array, or `-1` if it hasn't been seen yet.

**How it works:**
1. Compute `pos = hashFunc(x,n)`, the slot where the search starts.
2. While `hash[pos] != -1` (the slot is occupied), compare `nums[hash[pos]]` with `x`:
   - **Equal:** found it, return `hash[pos]`.
   - **Different:** this is a collision, since another number landed in this slot. Move on to the next slot (linear probing).
3. If we reach a `-1` slot, no slot in the probe sequence held the value, so it was never inserted. Return `-1`.

**Example with a collision** (table size 5, `hash(x) = x % 5`, `nums = [7, 12, 2]`, `target = 14`):
- `i = 0`: the complement is 7. Slot 2 is empty, so `check` returns `-1`. Insert index 0 into slot 2.
- `i = 1`: the complement is 2, which also maps to slot 2. There, `nums[0] = 7 ≠ 2`, so we move to slot 3, which is empty. `check` returns `-1`. Insert index 1 into slot 3, since slot 2 is already taken.
- `i = 2`: the complement is 12, which maps to slot 2. `nums[0] = 7 ≠ 12`, so we move on. At slot 3, `nums[1] = 12` ✓. `check` returns `1`, and the answer is `[1, 2]`.

## Main loop

For each index `i`:
1. Compute `complement = target - nums[i]`.
2. Call `check(complement)`. If it returns a valid index, the answer is `[that index, i]`.
3. Insert `i` into the table and continue.

## Why check before inserting

The loop maintains this invariant: **at the start of iteration `i`, the table contains exactly the indices `0` to `i-1`.** This has three benefits:

1. **An element is never paired with itself.** Since index `i` is not in the table yet, any index returned by `check` is smaller than `i`. If we inserted everything first, `nums = [3, 2, 4]` with `target = 6` would return `[0, 0]` (the 3 finding itself).
2. **Duplicates work naturally.** In `[3, 3]` with `target = 6`, the table is empty at `i = 0`, so the 3 is inserted. At `i = 1`, the complement 3 is found at index 0, and the answer is `[0, 1]`.
3. **Fewer collisions and early exit.** At iteration `i`, the table holds at most `i` elements, so probe sequences are shorter than in a fully populated table. And since the answer may show up midway through the array, we don't even need to insert every element.

## Complexity

- **Time:** O(n) on average, O(n²) in the worst case (heavy collisions)
- **Space:** O(n)
*/
