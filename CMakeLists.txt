cmake_minimum_required(VERSION 3.20)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # Generate compile commands

project(
	beetleventure
	VERSION 0.1.0
	DESCRIPTION "Beetleventure PSP"
	LANGUAGES CXX
)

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
	-Wpadded
)
# Copy assets folder to build
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_directory
	${CMAKE_SOURCE_DIR}/assets
	${CMAKE_BINARY_DIR}/assets
)


# Find header files
target_include_directories(${PROJECT_NAME} PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/src
	${PSPDEV}/psp/include
	${PSPDEV}/psp/include/oslib
)

# Link libraries
target_link_libraries(${PROJECT_NAME}
	PRIVATE
	stdc++
	osl        # 2D graphics library
	pspgu      # Graphics Utility
	pspgum     # Graphics Utility Matrix (Similar to legacy OpenGL)
	pspge      # Graphics engine control
	pspdisplay # Display/framebuffer management
	pspctrl    # Controller input
	pspaudio
	pspaudiolib # Hihger-level audio helpers built on pspaudio
	psppower    # CPU frequency, Battery status, Power management
	psprtc      # Real time clock
	psphprm      # Headphone Remote. Just here for osl

	# pspdebug     # Debug utilities
	# pspkernel  # Kernel APIs, Thread, Semaphores, Module information
	# pspnet     # Networking stack
	# psputility # OS dialogs, On-screen keyboard, message boxes, Savedata UI
	# pspvfpu    # VFPU helpers

	png
	z   # libpng dependency
	
	${PSP_LIBRARIES}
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
