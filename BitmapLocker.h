#pragma once

#include "stdafx.h"

class CBitmapLocker
{
public:
    CBitmapLocker(Bitmap* pBitmap, const Rect& rect, ImageLockMode lockMode, PixelFormat pixelFormat);
    ~CBitmapLocker();

    void Unlock();

    BitmapData* GetBitmapData();
    BYTE* GetScan0();
    int GetStride();
    bool IsLocked() const;

private:
    CBitmapLocker(const CBitmapLocker&);
    CBitmapLocker& operator=(const CBitmapLocker&);

    Bitmap* m_pBitmap;
    BitmapData m_bitmapData;
    bool m_bLocked;
};
