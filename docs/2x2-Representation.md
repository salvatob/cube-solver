## 2x2 Simple State
The cube is represented an array of colors, representing individual stickers.
There are 24 stickers on a 2x2 cube, and 6 colors, represented by an enum, that is backed by uint8_t.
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



## 2x2 Normalized Compressed State
The stickers are still the core data encoded in this state.

However this state offers a normalization, where the blue-orange-yellow corner is always in position back-left-down.
This doesn't affect the state search itself, but rather offers a more unified way of representation.

The second feature is, that with fixing three stickers, we only need to store 21.
Combined with the fact, that 7 color values (one is unknown) can be stored in 3 bits,
 we can store the entire 2x2 cube in 21*3=63 bits, so in one 64b integer.\
This 'compression' allows for a very easy way to keep track of visited states during search.

The stickers still have indices, however the three, that are fixed, are skipped 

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

```
          +----+----+
          |  0 |  1 |
          +----+----+
          |  2 |  3 |
+----+----+----+----+----+----+----+----+
|  4 |  5 |  8 |  9 | 12 | 13 | 16 | 17 |
+----+----+----+----+----+----+----+----+
|    |  7 | 10 | 11 | 14 | 15 | 18 |    |
+----+----+----+----+----+----+----+----+
          | 20 | 21 |
          +----+----+
          |    | 23 |
          +----+----+
```

