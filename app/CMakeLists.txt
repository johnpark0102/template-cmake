cmake_minimum_required (VERSION 3.15)

set(TARGET "MyTarget")

add_executable(${TARGET}
	"main.cpp"
	"run.cpp"
)

target_link_libraries(${TARGET} PRIVATE
	cpptrace::cpptrace
	spdlog::spdlog_header_only
	Threads::Threads
)
