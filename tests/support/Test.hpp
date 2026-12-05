#pragma once
#include <cstdlib>
#include <iostream>
inline void require(bool ok,const char* message){if(!ok){std::cerr<<"FAIL: "<<message<<'\n';std::exit(EXIT_FAILURE);}}