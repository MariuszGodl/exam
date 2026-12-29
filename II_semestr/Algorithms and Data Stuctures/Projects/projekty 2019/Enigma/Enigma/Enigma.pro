TEMPLATE = app
CONFIG += console c++11
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += main.cpp \
    Rotor.cpp \
    Reflector.cpp \
    EnigmaElement.cpp \
    Enigma.cpp \
    AlphabetPermutations.cpp

HEADERS += \
    Rotor.h \
    Reflector.h \
    Enigma.h \
    EnigmaElement.h
