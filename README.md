# Maximum Sum Queries

This repository contains a C++ solution to a problem of computing **maximum sums of consecutive subarrays** given query ranges.

## Problem Description

Given an array of integers and multiple queries, each query specifies a subarray (from index `start` to `end`). For each query, compute the **maximum sum of consecutive elements that ends at the last element of the subarray**.

## Input

- First line: `N Q` — number of elements and number of queries.  
- Second line: `N` integers — the array elements.  
- Next `Q` lines: `start end` — queries (0-indexed).

### Example Input:

<p>5 1
<p>1 -2 3 4 -1 
<p>0 4  

## Output

- `Q` lines, each line the maximum sum for the corresponding query.

### Example Output:
<p>6 

---

## Solution Idea

- Precompute the prefix sums of the array.  
- Track potential starting points of the sum sequences.  
- For each query, find the best starting point that maximizes the sum ending at the query’s last index.  
- Use a **block decomposition + sparse table approach** for efficient queries.

---



