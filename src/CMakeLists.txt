add_library( cube_solver_lib
        Parser.cpp
        Parser.h
        state/Simple2x2State.cpp
        state/Simple2x2State.h
        solvers/BFSSolver.cpp
        solvers/BFSSolver.h
        solvers/MoveGenerator.h
        Move.h
        state/NCState.cpp
        state/NCState.h
)

#target_include_directories(cube_solver_lib
#        PUBLIC
#        ${CMAKE_CURRENT_SOURCE_DIR}
#)

target_compile_features(cube_solver_lib PUBLIC cxx_std_23)