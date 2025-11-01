cmake_minimum_required(VERSION 3.22)
project(DLAPCodes)

set(CMAKE_CXX_STANDARD 14)

include_directories("include")

set(GUROBI_HOME "C:/gurobi1203/win64")
set(GUROBI_INCLUDE_DIR "${GUROBI_HOME}/include")
set(GUROBI_LIBRARY "${GUROBI_HOME}/lib")

include_directories(${GUROBI_INCLUDE_DIR})
link_directories(${GUROBI_LIBRARY})

add_executable(${PROJECT_NAME}
        "src/main.cpp" "src/State.cpp" "src/Problem.cpp" include/LPt.h src/LPt.cpp)

target_link_libraries(${PROJECT_NAME} gurobi_c++ gurobi110)

