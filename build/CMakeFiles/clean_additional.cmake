# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\OnlineEduPlatform_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\OnlineEduPlatform_autogen.dir\\ParseCache.txt"
  "OnlineEduPlatform_autogen"
  )
endif()
