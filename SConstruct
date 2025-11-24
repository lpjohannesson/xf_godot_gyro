#!/usr/bin/env python
import os
import sys

env = SConscript("godot-cpp/SConstruct")

env.Append(CPPPATH=['libs/mingw_dev_lib/include'])
env.Append(LIBPATH=['libs/mingw_dev_lib/lib'])

env.Append(LINKFLAGS=["-Wl,--dynamicbase","-Wl,--nxcompat"])
env.Append(CXXFLAGS =["-mwindows"])
env.Append(
    LIBS=[
        "SDL2",
        "SDL2main",
        "setupapi",
        "winmm",
        "user32",
        "gdi32",
        "dinput8",
        "dxguid",
        "dxerr8",
        "imm32",
        "ole32",
        "version",
        "uuid",
        "m",
        "oleaut32",
        "shell32"
    ]
)

env.Append(CPPPATH=["src/"])
sources = Glob("src/*.cpp")

library = env.SharedLibrary(
    "addons/gyromanager/libgyromanager{}{}".format(env["suffix"], env["SHLIBSUFFIX"]),
    source=sources,
)

Default(library)
