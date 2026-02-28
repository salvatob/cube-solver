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

