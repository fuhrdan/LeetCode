# 1961. Check If String Is a Prefix of Array

**Difficulty:** Easy  
**Topics:** Array, String, Two Pointers  
**Problem:** [LeetCode 1961](https://leetcode.com/problems/check-if-string-is-a-prefix-of-array/)

## Problem description

Given a string `s` and an array of nonempty strings `words`, determine
whether concatenating the first k words produces exactly `s`, for some
positive k no greater than the number of words. Return true if such a k
exists, or false otherwise.

## Examples

| s | words | Output |
| --- | --- | --- |
| `"iloveleetcode"` | `["i","love","leetcode","apples"]` | true |
| `"iloveleetcode"` | `["apples","i","love","leetcode"]` | false |
| `"hello"` | `["hello","world"]` | true |
| `"hell"` | `["hello","world"]` | false |
| `"helloworld"` | `["hello"]` | false |
| `"a"` | `["a"]` | true |

## Constraints

- `1 <= words.length <= 100`
- `1 <= words[i].length <= 20`
- `1 <= s.length <= 1000`
- All strings consist of lowercase English letters.

## Approach: Sequential character matching

1. Keep a single position index into s, initially zero.
2. Iterate through words from the beginning.
3. Compare each character of the current word against s at that position.
4. Return false immediately upon a mismatch or if s ends before the current
   word is fully matched.
5. After matching an entire word, return true if all characters of s have
   been consumed.
6. If the words are exhausted without matching all of s, return false.

No intermediate concatenated string is needed.

## Why it works

The position index represents exactly how many characters of s match the
concatenated words processed so far. This invariant is preserved whenever
a character matches.

If a mismatch occurs, no longer prefix of the word array can repair that
mismatch. If s ends midway through a word, it cannot equal a concatenation
of complete words. Conversely, if s ends exactly when a word finishes, the
words processed constitute a valid nonempty prefix. If all words are
consumed before s ends, there is no remaining prefix to try.

Therefore the algorithm returns true exactly when the required prefix exists.

## Complexity

Let n be the length of s and M the total number of characters in words.

- **Time:** O(min(M, n + 1)) for the matching loop, or O(n) worst case.
- **Auxiliary space:** O(1) for matching, with no concatenated buffer.
- **Input mutation:** None.

C++ uses the standard LeetCode by-value string parameter; if that parameter
is copied by the caller, the copy requires O(n) time and space. The algorithm
itself uses constant extra space. Rust uses borrowed ASCII byte slices
internally, which is appropriate for lowercase English-letter inputs.

## Implementations

| Language | Source |
| --- | --- |
| C | [1961.c](1961.c) |
| C++ | [1961.cpp](1961.cpp) |
| Java | [1961.java](1961.java) |
| Rust | [1961.rs](1961.rs) |

Each file uses the standard LeetCode submission signature. The Rust
implementation assumes that LeetCode supplies the Solution type.
