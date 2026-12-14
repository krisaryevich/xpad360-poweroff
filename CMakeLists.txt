cmake_minimum_required (VERSION 3.15)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("xpad360-poweroff")

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

add_executable (xpad360-poweroff WIN32 
	"src/WinMain.cpp"
	"src/XInputLoader.cpp"
	"src/ControllerSlot.cpp"
	"src/Window.cpp"
	"src/TrayIcon.cpp"
	"src/DeviceArrivalWatcher.cpp"
	"src/ControllerManager.cpp"
)
if(MSVC)
	target_compile_options(xpad360-poweroff PRIVATE /utf-8)
endif()

target_compile_definitions(xpad360-poweroff PRIVATE UNICODE _UNICODE)

target_link_libraries(xpad360-poweroff PRIVATE shell32)

set_property(TARGET xpad360-poweroff PROPERTY CXX_STANDARD 20)