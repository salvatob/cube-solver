add_executable( CubeSolverApp
        Main.cpp
)

target_link_libraries( CubeSolverApp
        PRIVATE
        cube_solver_lib
)