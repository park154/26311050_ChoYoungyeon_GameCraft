#pragma once

#include <Windows.h>
#include <string>

inline std::string ToGameText(const wchar_t* text)
{
    const int size = WideCharToMultiByte(CP_ACP, 0, text, -1, nullptr, 0, nullptr, nullptr);
    if (size <= 0)
        return {};

    std::string result(static_cast<size_t>(size), '\0');
    if (WideCharToMultiByte(CP_ACP, 0, text, -1, result.data(), size, nullptr, nullptr) == 0)
        return {};

    result.pop_back();
    return result;
}
