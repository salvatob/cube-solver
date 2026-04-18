add_library( cube_solver_lib
        Parser.cpp
        Parser.h
        state/2x2/State2.cpp
        state/2x2/State2.h
        solvers/BFSSolver.cpp
        solvers/BFSSolver.h
        solvers/MoveGenerator.h
        Move.h
        state/NCState2.cpp
        state/NCState2.h
        state/StateConcept.h
        state/2x2/NCState2.cpp
        state/2x2/NCState2.h
        state/2x2/State2Concept.h
)

#target_include_directories(cube_solver_lib
#        PUBLIC
#        ${CMAKE_CURRENT_SOURCE_DIR}
#)

target_compile_features(cube_solver_lib PUBLIC cxx_std_23)