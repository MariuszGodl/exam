cmake_minimum_required(VERSION 3.21)
project(untitled2)

set(CMAKE_CXX_STANDARD 23)

add_executable(untitled2 main.cpp World.cpp World.h Organism.cpp Organism.h Animal.cpp Animal.h Plant.cpp Plant.h Animals/Wolf.cpp Animals/Wolf.h Position.cpp Position.h Animals/Sheep.cpp Animals/Sheep.h Animals/Fox.cpp Animals/Fox.h Animals/Turtle.cpp Animals/Turtle.h Animals/Antelope.cpp Animals/Antelope.h Organism_list.h Organism_list.cpp AllOrganismsHeaders.h Plants/Grass.cpp Plants/Grass.h Plants/Sow_thistle.cpp Plants/Sow_thistle.h Plants/Guarana.cpp Plants/Guarana.h Plants/Belladonna.cpp Plants/Belladonna.h Plants/Hogweed.cpp Plants/Hogweed.h God.cpp God.h Menu.cpp Menu.h Animals/Human.cpp Animals/Human.h)
