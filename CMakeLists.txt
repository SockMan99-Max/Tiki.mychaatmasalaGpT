cmake_minimum_required(VERSION 3.10)

if(NOT DEFINED ENV{VITASDK})
    message(FATAL_ERROR "VITASDK is not set. Install VitaSDK and set VITASDK.")
endif()

include("$ENV{VITASDK}/share/vita.cmake" REQUIRED)

project(ColossusForbiddenLand C)

set(VITA_APP_NAME "Colossus Forbidden Land")
set(VITA_TITLEID "CFLD00001")
set(VITA_VERSION "01.00")

add_executable(${PROJECT_NAME} src/main.c)
target_link_libraries(${PROJECT_NAME} vita2d SceCtrl_stub SceDisplay_stub)

vita_create_self(eboot.bin ${PROJECT_NAME})
vita_create_vpk(${PROJECT_NAME}.vpk ${VITA_TITLEID} eboot.bin
    VERSION ${VITA_VERSION}
    NAME ${VITA_APP_NAME}
)
