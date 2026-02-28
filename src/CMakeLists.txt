add_library( cube_solver_lib
        Parser.cpp
        Parser.h
        State2.cpp
        State2.h
        solvers/BFSSolver.cpp
        solvers/BFSSolver.h
        solvers/MoveGenerator.h
        Move.h
        NCState.h
        NCState.cpp
)

#target_include_directories(cube_solver_lib
#        PUBLIC
#        ${CMAKE_CURRENT_SOURCE_DIR}
#)

target_compile_features(cube_solver_lib PUBLIC cxx_std_23)