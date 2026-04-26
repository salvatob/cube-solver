## How to run

Running the application is very easy. It accepts only one argument, which is the scramble in a uniform notation.

The notation can be obtained by visiting [this site for a 2x2 Cube](https://rubiks-cube-solver.com/2x2/)
or [this for a 3x3 Cube](https://rubiks-cube-solver.com/3x3/).

After selecting you scramble, you need to paste [this script](colorPicker.js) into the developer console (F12) and run it.
It should print a scramble string.

Here are some simple inputs to try:
- `RBWOBGOGRBRRYOWOWYWYYBGG`
- `GROBYWGOBRYWYWBRGOYWBROG`
- `RRWRRORROGGGGGGGGGWWBWWWWWYYYOYYYRYWYBBRBBRBBOOBOOBOOY`
- `RWGWWWWWOGRROOOOOOBGWGGGGGGBBWRRRRRROOWBBBBBBYYYYYYYYY`

So to run the program you do:
```powershell
./path_to_the_executable/CubeSolverApp [scramble]
```
