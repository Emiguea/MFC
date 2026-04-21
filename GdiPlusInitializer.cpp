#include "stdafx.h"
#include "GdiPlusInitializer.h"

CGdiPlusInitializer::CGdiPlusInitializer()
    : m_gdiplusToken(0)
{
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    Gdiplus::GdiplusStartup(&m_gdiplusToken, &gdiplusStartupInput, NULL);
}

CGdiPlusInitializer::~CGdiPlusInitializer()
{
    if (m_gdiplusToken != 0)
    {
        Gdiplus::GdiplusShutdown(m_gdiplusToken);
        m_gdiplusToken = 0;
    }
}
