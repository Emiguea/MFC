#pragma once

#include "stdafx.h"

class CGdiPlusInitializer
{
public:
    CGdiPlusInitializer()
        : m_gdiplusToken(0)
    {
        Gdiplus::GdiplusStartupInput gdiplusStartupInput;
        Gdiplus::GdiplusStartup(&m_gdiplusToken, &gdiplusStartupInput, NULL);
    }

    ~CGdiPlusInitializer()
    {
        if (m_gdiplusToken != 0)
        {
            Gdiplus::GdiplusShutdown(m_gdiplusToken);
            m_gdiplusToken = 0;
        }
    }

private:
    CGdiPlusInitializer(const CGdiPlusInitializer&);
    CGdiPlusInitializer& operator=(const CGdiPlusInitializer&);

    ULONG_PTR m_gdiplusToken;
};
