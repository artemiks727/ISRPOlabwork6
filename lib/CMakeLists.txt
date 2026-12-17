add_library(bmp bmp.cpp bmp.hpp)
add_library(watermark watermark.cpp watermark.hpp)
target_link_libraries(watermark PUBLIC bmp)
