# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\DouyinVideoList_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\DouyinVideoList_autogen.dir\\ParseCache.txt"
  "DouyinVideoList_autogen"
  )
endif()
