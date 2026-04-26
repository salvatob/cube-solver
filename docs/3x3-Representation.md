# 3x3 Cube representation

## State3
I have only implemented one 3x3 State.
It works very similarly to the State2 class. Meaning the cube is represented by an array of 54 enum values.
Here, the moving logic has been refined, balancing code simplicity, readability, and reusability, 
while retaining non horrible performance. See [/src/state/3x3/Permutations.cpp](../src/state/3x3/Permutations.cpp)


Index map:
```
               +----+----+----+
               |  0 |  1 |  2 |
               +----+----+----+
               |  3 |  4 |  5 |
               +----+----+----+
               |  6 |  7 |  8 |
+----+----+----+----+----+----+----+----+----+----+----+----+
|  9 | 10 | 11 | 18 | 19 | 20 | 27 | 28 | 29 | 36 | 37 | 38 |
+----+----+----+----+----+----+----+----+----+----+----+----+
| 12 | 13 | 14 | 21 | 22 | 23 | 30 | 31 | 32 | 39 | 40 | 41 |
+----+----+----+----+----+----+----+----+----+----+----+----+
| 15 | 16 | 17 | 24 | 25 | 26 | 33 | 34 | 35 | 42 | 43 | 44 |
+----+----+----+----+----+----+----+----+----+----+----+----+
               | 45 | 46 | 47 |
               +----+----+----+
               | 48 | 49 | 50 |
               +----+----+----+
               | 51 | 52 | 53 |
               +----+----+----+
```

## About my state implementation ideology 
Observant reader might notice, that a large part of State2 and State3 code is almost identical.
That is unfortunate, but due to time complexity of virtual method calls, defining a common abstract parent class
was not an option. 

The only solution I was able to think of, was to either accept that there will be some code duplication
and at least try to extract some common functionality into a [shared file](../src/state/StateShared.h),
or implement some rather complicated pattern that allows for compile time polymorphism,
such as [CRTP](https://en.wikipedia.org/wiki/Curiously_recurring_template_pattern).

There is also the idea of making the cube size itself a template parameter. That would retain compile time polymorphism,
however I decided against it. The 2x2 and 3x3 cubes are fundamentally pretty different puzzles, 
since on a 2x2 there are only corners, while 3x3 also has edges and centers.
I believe that these differences, mostly visible in different moving and rotation method implementation, 
are better bound on different classes, rather than two types of a same one.

In the end, the concept SolvableState is what binds these classes together.

In short, the code would be either slow, or very messy if I tried to join the classes.
