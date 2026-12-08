cmake_minimum_required( VERSION 3.20 )
project( DeliveryScheduler
  DESCRIPTION "Amazon delivery truck scheduling project"
  VERSION 1.0 )

add_executable( amazon_project )
target_sources( amazon_project PRIVATE
  src/main.cpp src/address.cpp src/address_list.cpp src/route.cpp
)
target_include_directories( amazon_project PRIVATE include )
target_compile_features( amazon_project PRIVATE cxx_std_23 )

find_package( OpenMP REQUIRED )
target_link_libraries( amazon_project PUBLIC OpenMP::OpenMP_CXX )

install( TARGETS amazon_project DESTINATION . )
