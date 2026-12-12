# core/CMakeLists.txt

set(L_CORE "${PROJECT_NAME}_Core")

add_library(${L_CORE} OBJECT # <---  Important.  --->  
	src/application/application.cpp
)

add_library(${PROJECT_NAME}::Core ALIAS ${L_CORE})

target_include_directories(${L_CORE}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/application>
        $<INSTALL_INTERFACE:include>
)