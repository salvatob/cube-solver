# 2x2 cube representation
I implemented two version of 2x2 cube. One aimed at nice visibility and approachable debugging. 
That allowed me to also implement a second, faster, but less transparent one.


## 2x2 Simple State (State2)
The cube is represented an array of colors (Enum values), representing individual stickers.
There are 24 stickers on a 2x2 cube, and 6 colors, represented by an enum, that is backed by uint8_t.
This state is not ideal for large state searches, since using it in a set (both tree-based and hash-based) is slow.  
However it still helped to set a baseline for the overall cube state class API, as well as providedd a support for 
debugging the much more complicated NCState

Map of sticker indices
```

          +----+----+
          |  0 |  1 |
          +----+----+
          |  2 |  3 |
+----+----+----+----+----+----+----+----+
|  4 |  5 |  8 |  9 | 12 | 13 | 16 | 17 |
+----+----+----+----+----+----+----+----+
|  6 |  7 | 10 | 11 | 14 | 15 | 18 | 19 |
+----+----+----+----+----+----+----+----+
          | 20 | 21 |
          +----+----+
          | 22 | 23 |
          +----+----+
```



## 2x2 Normalized Compressed State (NCState2)
The stickers are still the core data encoded in this state.

This state is normalized, that being  blue-orange-yellow corner is always in position back-left-down, yellow facing down.
This doesn't affect the state search itself, and actually cuts down the amount of valid states by a factor of 24.

The second feature is, that with fixing three stickers, we only need to store 21.
Combined with the fact, that 7 color values (one for unknown) can be stored in 3 bits,
 we can store the entire 2x2 cube in 21*3=63 bits, so in one 64b integer.
This compression allows for a very easy way to keep track of visited states during search with a help of a hashest.

The stickers still have indices, however the three, that are fixed, are skipped.
```
          +----+----+
          |  0 |  1 |
          +----+----+
          |  2 |  3 |
+----+----+----+----+----+----+----+----+
|  4 |  5 |  7 |  8 | 11 | 12 | 15 | 16 |
+----+----+----+----+----+----+----+----+
|    |  6 |  9 | 10 | 13 | 14 | 17 |    |
+----+----+----+----+----+----+----+----+
          | 18 | 19 |
          +----+----+
          |    | 20 |
          +----+----+
```
