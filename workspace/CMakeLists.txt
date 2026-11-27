CMAKE_MINIMUM_REQUIRED(VERSION 3.10)
PROJECT (TENIS)

INCLUDE_DIRECTORIES(${PROJECT_SOURCE_DIR}/include)

SET(COMMON_SRCS
    src/Mundo.cpp
    src/Esfera.cpp
    src/Plano.cpp
    src/Raqueta.cpp
    src/Vector2D.cpp
)

ADD_EXECUTABLE(tenis src/tenis.cpp ${COMMON_SRCS})

TARGET_LINK_LIBRARIES(tenis glut GL GLU)

add_executable(logger logger.cpp) #Tuberia P2

add_executable(bot bot.cpp) #Bot P3
