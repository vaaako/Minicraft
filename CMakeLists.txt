cmake_minimum_required(VERSION 3.20)
project(
	minicraft-psp
	VERSION 0.1.0
	DESCRIPTION "Beetleventure PSP"
	LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # Generate compile commands


# Find files recursively
file(GLOB_RECURSE SOURCES
	CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

# Set up executable
add_executable(${PROJECT_NAME} ${SOURCES})
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)
target_compile_options(${PROJECT_NAME} PRIVATE
	-O2 # -O3 may cause bugs on MIPS toolchain
	-G0 # Disable small data optimization. Avoids some issues
	-Wall
)


# Add PSP headers
target_include_directories(${PROJECT_NAME} PRIVATE
	${PSPDEV}/psp/include
	${PSPDEV}/psp/include/oslib
)

# Link libraries
target_link_libraries(${PROJECT_NAME}
	PUBLIC stdc++
	PUBLIC ${PSP_LIBRARIES}
)

# Create EBOOT
create_pbp_file(
	TARGET ${PROJECT_NAME}
	TITLE ${PROJECT_NAME}
	# ICON_PATH (ICON0.PNG - 144x80)
	# BACKGROUND_PATH (PIC1.PNG - 480x272)
	# PREVIEW_PATH - Overlay image shown on top of the background (PIC0.PNG - 310x180)

	# Ex: ICON_PATH ${CMAKE_SOURCE_DIR}/assets/icon0.png
)
