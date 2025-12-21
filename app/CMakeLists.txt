cmake_minimum_required (VERSION 3.15)

set(TARGET "MyTarget")

add_executable(${TARGET}
	"main.cpp"
 )

target_link_libraries(${TARGET} PRIVATE
	cpptrace::cpptrace
	cxxopts::cxxopts
	spdlog::spdlog
	Threads::Threads
)
