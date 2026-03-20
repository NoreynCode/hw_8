cmake_minimum_required(VERSION 3.12)

set(PATCH_VERSION "1" CACHE STRING "Patch version")
set(PROJECT_VERSION 0.0.${PATCH_VERSION})

project(bayan VERSION ${PROJECT_VERSION})

option(WITH_BOOST_TEST "Whether to build Boost test" ON)

# Поиск необходимых компонентов Boost
find_package(Boost REQUIRED 
    filesystem 
    system 
    program_options
)

if(WITH_BOOST_TEST)
    find_package(Boost REQUIRED unit_test_framework)
endif()

# Библиотека bayan_lib
add_library(bayan_lib STATIC
    src/crc32_hash.cpp
    src/directory_scanner.cpp
    src/duplicate_finder.cpp
    src/file_info.cpp
    src/lazy_file.cpp
    src/mask_matcher.cpp
    src/md5_hash.cpp
)

target_include_directories(bayan_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${Boost_INCLUDE_DIRS}
)

target_link_libraries(bayan_lib PUBLIC
    Boost::filesystem
    Boost::system
    pthread
)

set_target_properties(bayan_lib PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    POSITION_INDEPENDENT_CODE ON
)

# Основной исполняемый файл
add_executable(bayan src/main.cpp)

set_target_properties(bayan PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

target_include_directories(bayan PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${Boost_INCLUDE_DIRS}
)

target_link_libraries(bayan PRIVATE
    bayan_lib
    Boost::program_options
    Boost::filesystem
    Boost::system
)

if(WITH_BOOST_TEST)
    add_executable(bayan_tests tests/tests.cpp)
    
    set_target_properties(bayan_tests PROPERTIES
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
        COMPILE_DEFINITIONS BOOST_TEST_DYN_LINK
    )
    
    target_include_directories(bayan_tests PRIVATE 
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${Boost_INCLUDE_DIRS}
    )
    
    target_link_libraries(bayan_tests
        bayan_lib
        Boost::unit_test_framework
        Boost::program_options
        Boost::filesystem
        Boost::system
    )
endif()

# Настройки компиляции
if (MSVC)
    target_compile_options(bayan PRIVATE /W4)
    target_compile_options(bayan_lib PRIVATE /W4)
    if(WITH_BOOST_TEST)
        target_compile_options(bayan_tests PRIVATE /W4)
    endif()
else ()
    target_compile_options(bayan PRIVATE -Wall -Wextra -pedantic -Werror)
    target_compile_options(bayan_lib PRIVATE -Wall -Wextra -pedantic -Werror)
    if(WITH_BOOST_TEST)
        target_compile_options(bayan_tests PRIVATE -Wall -Wextra -pedantic -Werror)
    endif()
endif()

# Установка
install(TARGETS bayan RUNTIME DESTINATION bin)
install(TARGETS bayan_lib ARCHIVE DESTINATION lib)
install(DIRECTORY include/ DESTINATION include)

# CPack настройки
set(CPACK_GENERATOR DEB)
set(CPACK_PACKAGE_NAME "bayan")
set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")
set(CPACK_PACKAGE_CONTACT "example@example.com")
set(CPACK_DEBIAN_PACKAGE_DEPENDS "libboost-filesystem-dev, libboost-system-dev, libboost-program-options-dev")
include(CPack)

# Тестирование
if(WITH_BOOST_TEST)
    enable_testing()
    add_test(NAME bayan_tests COMMAND bayan_tests)
endif()