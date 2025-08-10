file(GLOB RATGEN_SRC cpp/*.cpp)
file(GLOB RATGEN_HEADER hpp/*.hpp)

add_executable(ratgen ${RATGEN_SRC} ${RATGEN_HEADER})
if (WIN32)
    # ensure the exe doesnt need to find dlls at runtime
    target_compile_options(ratgen PRIVATE
        -static-libgcc
        -static-libstdc++
        -mthreads
    )
    target_link_options(ratgen PRIVATE
        -static-libgcc
        -static-libstdc++
    )
elseif(UNIX)
    # target Unix when compiling
    target_link_libraries(ratgen PRIVATE pthread)
endif()