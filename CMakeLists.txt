cmake_minimum_required(VERSION 3.24)
include(FetchContent)

project(raytrace_challenge)

include(GoogleTest)

set (CMAKE_CXX_STANDARD 14)
set (CMAKE_CXX_STANDARD_REQUIRED ON)

# Uncomment to enable gprof
# SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pg")
# SET(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -pg")
# SET(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -pg")

find_package(PNG REQUIRED)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

find_package(ZLIB REQUIRED)

enable_testing()

set(MODULE_SOURCES src/modules/tuples.cpp
            src/modules/utils.cpp
            src/modules/color.cpp
            src/modules/canvas.cpp
            src/modules/matrix.cpp
            src/modules/rays.cpp
            src/modules/sphere.cpp
            src/modules/matrix_operators.cpp
            src/modules/tuple_operators.cpp
            src/modules/material.cpp
            src/modules/light.cpp
            src/modules/world.cpp
            src/modules/camera.cpp
            src/modules/shape.cpp
            src/modules/plane.cpp
            src/modules/pattern.cpp
            src/modules/cube.cpp
            src/modules/cylinder.cpp
            src/modules/group.cpp
            src/modules/triangle.cpp
            src/modules/objparser.cpp
            src/modules/aabb.cpp
            src/modules/bvh.cpp
            src/modules/hittable_list.cpp
            )


set (TESTS src/tests/tupletests.cpp 
            src/tests/colortests.cpp
            src/tests/canvastests.cpp
            src/tests/utilstests.cpp
            src/tests/matrixtests.cpp
            src/tests/transformationtests.cpp
            src/tests/raytests.cpp
            src/tests/shadertests.cpp
            src/tests/worldtests.cpp
            src/tests/cameratests.cpp
            src/tests/patterntests.cpp
            src/tests/cubetests.cpp
            src/tests/cylindertests.cpp
            src/tests/grouptests.cpp
            src/tests/triangletests.cpp
            src/tests/parsertests.cpp
            )


if(APPLE)
set(OMP_ROOT "/opt/homebrew/opt/libomp")
set(OMP_INCLUDE "${OMP_ROOT}/include")
set(OMP_LIB "${OMP_ROOT}/lib")
set(OMP "omp")
Message("${OMP_LIB}")
Message("${OMP_ROOT}")
Message("${OMP_INCLUDE}")
Message("${OMP}")
else()
find_package(OpenMP REQUIRED)
set(OMP OpenMP::OpenMP_CXX)
endif()


add_library(rays ${MODULE_SOURCES})
target_link_libraries(rays PNG::PNG ${OMP})
target_include_directories(rays PUBLIC src/include ${OMP_INCLUDE})
target_link_directories(rays PUBLIC ${OMP_LIB})


# Now simply link against gtest or gtest_main as needed. Eg
add_executable(gtesttest gtesttest.cpp)
target_link_libraries(gtesttest  GTest::gtest_main)

# Build the unit tests and add them

add_definitions(-DTEST_DATA_FOLDER="${CMAKE_CURRENT_SOURCE_DIR}/testdata/")
add_executable(unittests ${TESTS})
target_include_directories(unittests PUBLIC  src/include)
target_link_libraries(unittests  GTest::gtest_main rays)

include(GoogleTest)
gtest_discover_tests(unittests)


# Build a simple test applicaiton
add_executable(app1 src/app1.cpp)
target_include_directories(app1 PUBLIC src/include)
target_link_libraries(app1 rays)

# Build a simple test applicaiton
add_executable(app2 src/app2.cpp)
target_include_directories(app2 PUBLIC src/include)
target_link_libraries(app2 rays)

# Build a simple test applicaiton
add_executable(app3 src/app3.cpp)
target_include_directories(app3 PUBLIC src/include)
target_link_libraries(app3 rays)

# Build a simple test applicaiton
add_executable(app4 src/app4.cpp)
target_include_directories(app4 PUBLIC src/include)
target_link_libraries(app4 rays)


# Build a simple test applicaiton
add_executable(app5 src/app5.cpp)
target_include_directories(app5 PUBLIC src/include)
target_link_libraries(app5 rays) 

# Build a simple test applicaiton
add_executable(app6 src/app6.cpp)
target_include_directories(app6 PUBLIC src/include)
target_link_libraries(app6 rays) 

# Build a simple test applicaiton
add_executable(app7 src/app7.cpp)
target_include_directories(app7 PUBLIC src/include )
target_link_libraries(app7 rays ) 

# Build a simple test applicaiton
add_executable(objrender src/objrender.cpp)
target_include_directories(objrender PUBLIC src/include )
target_link_libraries(objrender rays ) 
