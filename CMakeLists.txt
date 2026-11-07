cmake_minimum_required(VERSION 3.16)
project(COP3003_ShoppingCart VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 COMPONENTS Widgets QUIET)
if(QT_FOUND)
  find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Widgets REQUIRED)
  set(QT_WIDGETS_TARGET Qt${QT_VERSION_MAJOR}::Widgets)
else()
  message(STATUS "Qt Widgets not found: GUI target will be omitted; core and tests remain available.")
endif()

add_library(shopping_cart_core
  src/Product.cpp src/Catalog.cpp src/CartItem.cpp src/ShoppingCart.cpp
  src/Customization.cpp src/PersonalInfo.cpp src/Order.cpp src/FileManager.cpp)
target_include_directories(shopping_cart_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(shopping_cart_core PUBLIC cxx_std_17)

if(QT_FOUND)
  add_executable(shopping_cart WIN32
    src/main.cpp gui/CartWindow.cpp gui/CartWindow.h gui/CartWindow.ui)
  target_include_directories(shopping_cart PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/gui)
  target_link_libraries(shopping_cart PRIVATE shopping_cart_core ${QT_WIDGETS_TARGET})
endif()

include(CTest)
if(BUILD_TESTING)
  add_executable(shopping_cart_tests tests/shopping_cart_tests.cpp)
  target_link_libraries(shopping_cart_tests PRIVATE shopping_cart_core)
  add_test(NAME shopping_cart_tests COMMAND shopping_cart_tests)
endif()

file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/data)
configure_file(data/cart.txt data/cart.txt COPYONLY)

