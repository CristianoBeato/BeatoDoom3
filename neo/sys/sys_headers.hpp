
#pragma once

// c/c++ standarts
#include <time.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>

// STD C++ 17
#include <cstdio>
#include <cstdlib>
#include <cstdarg>
#include <cstddef>
#include <cstring>
#include <typeinfo>
#include <algorithm>
#include <functional>

// SDL3 common
#include <SDL3/SDL_stdinc.h>	
#include <SDL3/SDL_assert.h>
#include <SDL3/SDL_endian.h>
#include <SDL3/SDL_cpuinfo.h>
#include <SDL3/SDL_loadso.h>
#include <SDL3/SDL_cpuinfo.h>

#include <pmmintrin.h> // prefetch
#include <smmintrin.h> // SSSE 3 header  
#include <immintrin.h> // for FMA 

// Cabeçalho multiplataforma para intrínsecos x86
#ifdef _MSC_VER
    #include <intrin.h>
#else
    #include <x86intrin.h>
#endif
