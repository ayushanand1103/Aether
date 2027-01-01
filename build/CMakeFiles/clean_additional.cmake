# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  [[CMakeFiles\aether_autogen.dir\AutogenUsed.txt]]
  [[CMakeFiles\aether_autogen.dir\ParseCache.txt]]
  "aether_autogen"
  )
endif()
