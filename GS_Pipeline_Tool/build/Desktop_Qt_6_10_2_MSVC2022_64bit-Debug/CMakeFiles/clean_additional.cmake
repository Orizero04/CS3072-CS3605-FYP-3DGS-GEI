# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\GS_Pipeline_Tool_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\GS_Pipeline_Tool_autogen.dir\\ParseCache.txt"
  "GS_Pipeline_Tool_autogen"
  )
endif()
