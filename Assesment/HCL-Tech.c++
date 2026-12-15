This is the **Maximum Product of Three Numbers** problem.

**DSA Pattern: Greedy + Sorting / Array Traversal**

Given an integer array, find the maximum product possible by multiplying any three distinct elements.

## **1. Example**

```
Input:  [1, 10, -5, 1, -100]

Output: 5000
```

Explanation:

\\[ (-100)\times(-5)\times10 = 5000 \\]

Why? Multiplying two negative numbers produces a positive number.

## **2. Important observation**

The maximum product can come from only two possibilities:

1. The three largest numbers.
2. The two smallest (most negative) numbers multiplied by the largest number.

For example:

```
arr = {-10, -10, 1, 3, 5}
```

Option 1:

\\[ 5\times3\times1=15 \\]

Option 2:

\\[ (-10)\times(-10)\times5=500 \\]

Answer = 500.

## **3. Solution: Without sorting (O(n))**

This is the optimized solution. We maintain five variables:

- `max1`: Largest number.
- `max2`: Second largest.
- `max3`: Third largest.
- `min1`: Smallest number.
- `min2`: Second smallest.

```
#include <bits/stdc++.h>
using namespace std;

long long maximumProduct(vector<int>& nums) {

    long long max1 = LLONG_MIN;
    long long max2 = LLONG_MIN;
    long long max3 = LLONG_MIN;

    long long min1 = LLONG_MAX;
    long long min2 = LLONG_MAX;

    for (int x : nums) {

        // Find three largest numbers
        if (x > max1) {
            max3 = max2;
            max2 = max1;
            max1 = x;
        }
        else if (x > max2) {
            max3 = max2;
            max2 = x;
        }
        else if (x > max3) {
            max3 = x;
        }

        // Find two smallest numbers
        if (x < min1) {
            min2 = min1;
            min1 = x;
        }
        else if (x < min2) {
            min2 = x;
        }
    }

    long long option1 = max1 * max2 * max3;
    long long option2 = min1 * min2 * max1;

    return max(option1, option2);
}

int main() {

    vector<int> nums = {1, 10, -5, 1, -100};

    cout << maximumProduct(nums);

    return 0;
}
```

**Time complexity:** O(n)

**Auxiliary space:** O(1)

## **5. Dry run**

Input:

```
{-10, -10, 1, 3, 5}
```

| Variable | Final value |
| -------- | ----------- |
| max1     | 5           |
| max2     | 3           |
| max3     | 1           |
| min1     | -10         |
| min2     | -10         |

Option 1:

\\[ 5\times3\times1=15 \\]

Option 2:

\\[ (-10)\times(-10)\times5=500 \\]

Final answer: 500

## **6. Important test cases**

| Input                  | Expected output |
| ---------------------- | --------------- |
| `{1,2,3,4}`            | 24              |
| `{-10,-10,5,2}`        | 500             |
| `{-5,-4,-3,-2}`        | -24             |
| `{0,0,0,2}`            | 0               |
| `{-100,-100,-100,1,2}` | 20000           |

Remember: The array must contain at least three elements.