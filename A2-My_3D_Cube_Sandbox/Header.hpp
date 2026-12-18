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

inline int Window_Width = 450, Window_Height = 800, Window_Pos_x = 0, Window_Pos_y = 0;
inline const char *Project_Title = "3D Cube Sandbox";
inline int Max_FPS = 60;
inline Vector3 User_Position = { 0.0f, 1.0f, 0.0f };
inline float speed = 300.0f;
inline float dt = 0.0f;
inline Camera3D camera = {
    .position = { 10.0f, 10.0f, 10.0f },
    .target = { 0.0f, 0.0f, 0.0f },
    .up = { 0.0f, 1.0f, 0.0f },
    .fovy = 45.0f,
    .projection = CAMERA_PERSPECTIVE
};

void Initialize_Project();
void Loop_Project();

#endif