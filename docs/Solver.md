## Solver
The solving algorithm I have chosen is BFS, with a set for visited states, along with a simple pruning technique.
 It is also pretty well abstracted. The concept needed for a state to be solved basically requires only
- method to check it the state is solved
- method to execute a move on the state
- some way to generate next states from an initial one
- the state mush be hashable

Based on my testing, using a hashset for the visited nodes is about 15% faster that using a normal tree-based set.

### Results
#### 2x2
The NCState2 is very good because is is trivially hashable (since it is represented only by 63 bits).
On my average laptop (12 x 3294 MHz CPU s, running on a single thread), the solver can find a solution for
a farthest scramble (11 moves) in about 3.5 seconds. Most common scramble, 9 moves, can be solved in under 1 second.



#### 3x3
Sadly, the 3x3 state space is too large to traverse only with a naive BFS approach.
It would definitely help to use a Kociemba's two phase algorithm. That would require implementation of at least one
more 3x3 state class, but if I am not mistaken, the solver would actually not need any changes.


