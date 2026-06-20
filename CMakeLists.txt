cmake_minimum_required(VERSION 3.10)
project(mp4_viewer)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK4 REQUIRED gtk4)
pkg_check_modules(AVFORMAT REQUIRED libavformat)
pkg_check_modules(AVUTIL REQUIRED libavutil)
pkg_check_modules(AVCODEC REQUIRED libavcodec)
pkg_check_modules(SWSCALE REQUIRED libswscale)

set(MP4_INCLUDE_DIRS src)
set(MP4_SOURCES main.c src/main_window.c src/control_buttons.c src/file_handler.c src/display_info.c src/mp4_parser.c src/video_renderer.c)
add_executable(mp4_viewer ${MP4_SOURCES})

# add_executable(read_mp4 read_mp4.c)
# target_link_libraries(read_mp4 ${AVFORMAT_LIBRARIES} ${AVUTIL_LIBRARIES} ${AVCODEC_LIBRARIES})
# target_include_directories(read_mp4 PRIVATE ${AVFORMAT_INCLUDE_DIRS} ${AVUTIL_INCLUDE_DIRS} ${AVCODEC_INCLUDE_DIRS})
target_link_libraries(mp4_viewer ${GTK4_LIBRARIES} ${AVFORMAT_LIBRARIES} ${AVUTIL_LIBRARIES} ${AVCODEC_LIBRARIES} ${SWSCALE_LIBRARIES})
target_include_directories(mp4_viewer PRIVATE ${GTK4_INCLUDE_DIRS} ${MP4_INCLUDE_DIRS} ${AVFORMAT_INCLUDE_DIRS} ${AVUTIL_INCLUDE_DIRS} ${AVCODEC_INCLUDE_DIRS} ${SWSCALE_INCLUDE_DIRS})
