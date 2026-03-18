#include <Windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <wrl/client.h>

#include <array>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#pragma comment(lib, "d2d1")
#pragma comment(lib, "dwrite.lib")

using Microsoft::WRL::ComPtr;
using std::array;
using std::function;
using std::make_unique;
using std::unique_ptr;
using std::unordered_map;
using std::vector;
using std::wstring;
