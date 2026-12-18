#ifndef HEADER_HPP
#define HEADER_HPP

#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ios>
#include <iosfwd>
#include <istream>
#include <ostream>
#include <streambuf>
#include <cstdio>
#include <print>       
#include <syncstream>  
#include <string>
#include <string_view> 
#include <cstring>
#include <cctype>
#include <cwchar>
#include <cwctype>
#include <charconv>    
#include <format>      
#include <regex>
#include <vector>
#include <array>
#include <list>
#include <forward_list>
#include <deque>
#include <map>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <stack>
#include <queue>
#include <span>        
#include <bitset>
#include <algorithm>
#include <numeric>
#include <iterator>
#include <ranges>     
#include <execution>   
#include <memory>
#include <memory_resource> 
#include <new>
#include <scoped_allocator>
#include <utility>
#include <tuple>
#include <optional>    
#include <variant>     
#include <any>         
#include <functional>
#include <type_traits>
#include <typeindex>
#include <typeinfo>
#include <concepts>    
#include <compare>     
#include <version>     
#include <source_location> 
#include <cstdint>
#include <cstddef>
#include <climits>
#include <cfloat>
#include <limits>
#include <cstdlib>
#include <cstdarg>
#include <cmath>
#include <complex>
#include <valarray>
#include <random>
#include <ratio>
#include <numbers>     
#include <bit>         
#include <chrono>
#include <ctime>
#include <filesystem>  
#include <locale>
#include <codecvt>
#include <thread>
#include <mutex>
#include <shared_mutex>
#include <condition_variable>
#include <future>
#include <atomic>
#include <stop_token>  
#include <semaphore>   
#include <latch>       
#include <barrier>     
#include <coroutine>  
#include <stdexcept>
#include <exception>
#include <system_error>
#include <cassert>
#include <cerrno>
#include <csignal>
#include "raylib.h"


Camera3D camera = { 0 };
    camera.position = (Vector3){ 10.0f, 10.0f, 10.0f }; 
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };      
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          
    camera.fovy = 45.0f;                                
    camera.projection = CAMERA_PERSPECTIVE;             

    Vector3 cubePosition = { 0.0f, 1.0f, 0.0f };

#endif