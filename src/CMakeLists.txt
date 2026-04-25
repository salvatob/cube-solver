add_library( cube_solver_lib
        Parser.cpp
        Parser.h
        solvers/BFSSolver.cpp
        solvers/BFSSolver.h
        solvers/MoveGenerator.h
        Move.h
        Move.cpp
        state/2x2/State2.h
        state/2x2/State2.cpp
        state/2x2/NCState2.cpp
        state/2x2/NCState2.h
        state/2x2/State2Concept.h
        state/3x3/State3.cpp
        state/3x3/State3.h
        state/StateShared.cpp
        state/StateShared.h
        state/3x3/Permutations.cpp
)

target_compile_features(cube_solver_lib PUBLIC cxx_std_23)
