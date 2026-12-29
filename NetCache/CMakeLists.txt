# CMakeList.txt : CMake project for NetCache, include source and define
# project specific logic here.
#

cmake_minimum_required(VERSION 4.3)

project(NetCache LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add source to this project's executable
add_executable(NetCache)

set_property(TARGET NetCache PROPERTY CXX_STANDARD 23)

target_compile_definitions(NetCache PRIVATE NETCACHE_SOURCE_DIR="${CMAKE_SOURCE_DIR}")

# Set the NetCache version
target_compile_definitions(NetCache PRIVATE NETCACHE_VERSION=1)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
	target_compile_definitions(NetCache PRIVATE NETCACHE_DEBUG)
endif()

if(WIN32)
	target_compile_definitions(NetCache PRIVATE UNICODE _UNICODE)
	target_compile_definitions(NetCache PRIVATE _WIN32_WINNT=0x0601)
endif()

if(MSVC)
	target_compile_definitions(NetCache PRIVATE NETCACHE_MSVC)
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
	target_compile_definitions(NetCache PRIVATE NETCACHE_CLANG)
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
	target_compile_definitions(NetCache PRIVATE NETCACHE_GCC)
endif()

if (WIN32)
	target_compile_definitions(NetCache PRIVATE NETCACHE_WIN32)
elseif (APPLE)
	target_compile_definitions(NetCache PRIVATE NETCACHE_APPLE)
elseif (UNIX)
	target_compile_definitions(NetCache PRIVATE NETCACHE_LINUX)
endif()

# Specify the common OS independent source files for the NetCache project
target_sources(NetCache PRIVATE
	"src/framework/Bitmask.h"
	"src/framework/Concepts.h"
	"src/framework/StringHash.h"
	"src/framework/StringHash.cpp"
	"src/framework/ByteBuffer.h"
	"src/framework/ByteBuffer.cpp"
	"src/framework/CmdDispatcher.h"
	"src/framework/CmdDispatcher.cpp"
	"src/framework/Cvar.h"
	"src/framework/Cvar.cpp"
	"src/framework/CvarSystem.h"
	"src/framework/CvarSystem.cpp"
	"src/framework/log/Log.h"
	"src/framework/log/Log.cpp"
	"src/framework/log/driver/Driver.h"
	"src/framework/log/driver/Driver.cpp"
	"src/framework/log/entry/Entry.h"
	"src/framework/log/entry/Entry.cpp"
	"src/framework/log/entry/EntryBuilder.h"
	"src/framework/log/entry/EntryBuilder.cpp"
	"src/framework/log/sink/Sink.h"
	"src/framework/log/sink/Sink.cpp"
	"src/framework/log/sink/file/FileSink.h"
	"src/framework/log/sink/file/FileSink.cpp"
	"src/framework/log/sink/console/ConsoleSink.h"
	"src/framework/log/sink/console/ConsoleSink.cpp"
	"src/framework/log/formatter/config/FormatterConfig.h"
	"src/framework/log/formatter/text/TextFormatter.h"
	"src/framework/log/formatter/text/basic/BasicTextFormatter.h"
	"src/framework/log/formatter/text/basic/BasicTextFormatter.cpp"
	"src/framework/log/policy/Policy.h"
	"src/framework/log/policy/level/LevelPolicy.h"
	"src/framework/log/policy/level/LevelPolicy.cpp"
	"src/framework/log/policy/trace/StacktracePolicy.h"
	"src/framework/log/policy/trace/StacktracePolicy.cpp"
	"src/framework/log/policy/trace/SourceLocationPolicy.h"
	"src/framework/log/policy/trace/SourceLocationPolicy.cpp"

	"src/network/Asio.h"
	"src/network/Asio.cpp"
	"src/network/Server.h"
	"src/network/Server.cpp"
	"src/network/Channel.h"
	"src/network/Channel.cpp"
	"src/network/ChannelManager.h"
	"src/network/ChannelManager.cpp"
	"src/network/Client.h"
	"src/network/Session.h"
	"src/network/Session.cpp"

	"src/protocol/ProtocolFactory.h"
	"src/protocol/Framer.h"
	"src/protocol/Parser.h"

	"src/application/cache/Cache.h"
	"src/application/cache/Cache.cpp"
	"src/application/cache/store/KVStore.h"
	"src/application/cache/store/KVStore.cpp"
	"src/application/cmd/Cmd.h"
	"src/application/cmd/handlers/GetCmd.h"
	"src/application/cmd/handlers/GetCmd.cpp"
	"src/application/cmd/handlers/SetCmd.h"
	"src/application/cmd/handlers/SetCmd.cpp"
	"src/application/cmd/handlers/DelCmd.h"
	"src/application/cmd/handlers/DelCmd.cpp"
	"src/application/protocol/ProtocolFactoryImpl.h"
	"src/application/protocol/ProtocolFactoryImpl.cpp"
	"src/application/protocol/FramerImpl.h"
	"src/application/protocol/FramerImpl.cpp"
	"src/application/protocol/ParserImpl.h"
	"src/application/protocol/ParserImpl.cpp"
	"src/application/protocol/Response.h"
	"src/application/protocol/Response.cpp"

	"src/Main.cpp"
)

message(STATUS "The full source include path is ${CMAKE_CURRENT_SOURCE_DIR}/src")
target_include_directories(NetCache PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

# Add the ASIO library as an interface target
add_library(asio INTERFACE)

target_include_directories(asio SYSTEM INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/libs/asio/include")

target_compile_definitions(asio INTERFACE ASIO_STANDALONE)

if(WIN32)
	target_compile_definitions(asio INTERFACE ASIO_HAS_IOCP)
elseif(UNIX)
	target_compile_definitions(asio INTERFACE ASIO_HAS_IO_URING)
endif()

target_link_libraries(NetCache PRIVATE asio)

set_target_properties(NetCache PROPERTIES COMPILE_WARNING_AS_ERROR ON)

# Set up all the compiler options here
# MSVC compiler options
if(MSVC)
	# For external libraries
	target_compile_options(NetCache PRIVATE
		"/external:W0"
		"/external:anglebrackets"
		"/analyze:external-"
	)

	# Common options for all build types
	target_compile_options(NetCache PRIVATE
		"/W4"
		"/WX"
		"/permissive-"
		"/analyze"
		"/MP"
		"/Zc:__cplusplus"
	)

	# Debug build compiler options
	if(CMAKE_BUILD_TYPE STREQUAL "Debug")
		target_compile_options(NetCache PRIVATE
			"/Zi"
			"/fsanitize=address"
			"/Od"
			"/JMC"
		)

		# Ensure PDB file is generated (Win32)
		target_link_options(NetCache PRIVATE "/DEBUG")

	# Release build compiler options
	elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
		target_compile_options(NetCache PRIVATE
			"/O2"
			"/GL"
			"/LTCG"
			"/Gw"
			"/Z7"
		)
	endif()

# CLANG and GCC compiler options
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
	# Common options for all build types
	target_compile_options(NetCache PRIVATE
		"-Wall"
		"-Werror"
		"-Wpedantic"
		"-fanalyzer"
		"-fvisibility=hidden"
	)

	# Debug build compiler options
	if(CMAKE_BUILD_TYPE STREQUAL "Debug")
		target_compile_options(NetCache PRIVATE
			"-fsanitize=address"
			"-fsanitize=leak"
			"-fsanitize=undefined"
			"--fsanitize=thread"
			"-O0"
		)

		target_link_options(NetCache PRIVATE
			"-fsanitize=address"
			"-fsanitize=leak"
			"-fsanitize=undefined"
			"--fsanitize=thread"
		)

	# Release build compiler options
	elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
		target_compile_options(NetCache PRIVATE
			"-O3"
			"-flto"
		)
	endif()
endif()

# TODO: Add tests and install targets if needed.
