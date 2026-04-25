#pragma once

#include "stdafx.h"

class CGdiPlusInitializer
{
public:
    CGdiPlusInitializer();
    ~CGdiPlusInitializer();

private:
    CGdiPlusInitializer(const CGdiPlusInitializer&);
    CGdiPlusInitializer& operator=(const CGdiPlusInitializer&);

    ULONG_PTR m_gdiplusToken;
};
